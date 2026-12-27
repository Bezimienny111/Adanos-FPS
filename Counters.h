// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <windows.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <algorithm>
#include <cmath>
#include <map>
#include <string>
#include <vector>

#pragma comment(lib,"pdh.lib")

namespace monitor {
enum Metric : unsigned { Ram=1, Vram=2, Cpu=4, Gpu=8 };
struct Sample {
    double ram=-1,ramTotal=-1,vram=-1,cpu=-1,gpu=-1;
};

inline bool valid(const PDH_FMT_COUNTERVALUE& v) {
    return (v.CStatus==PDH_CSTATUS_VALID_DATA || v.CStatus==PDH_CSTATUS_NEW_DATA) &&
           std::isfinite(v.doubleValue) && v.doubleValue>=0;
}

struct Engines {
    std::map<std::wstring,double> totals;
    double busiest=-1;
    void add(std::wstring_view instance,double usage) {
        // Sum processes on the same physical engine, never different engines or GPUs.
        auto start=instance.find(L"luid_");
        auto end=instance.find(L"_engtype_");
        if (start==instance.npos || end==instance.npos || end<=start ||
            instance.find(L"_eng_",start)>=end) return;
        auto& total=totals[std::wstring(instance.substr(start,end-start))];
        total+=usage;
        busiest=std::max(busiest,std::min(100.,total));
    }
};

class Counters {
    PDH_HQUERY query{};
    PDH_HCOUNTER cpu{},gpu{},memory{};
    std::vector<BYTE> buffer;

    template<class F>
    void values(PDH_HCOUNTER counter,F accept) {
        if (!counter) return;
        DWORD bytes=DWORD(buffer.size()),count{};
        auto data=[&](){return reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());};
        auto status=PdhGetFormattedCounterArrayW(counter,PDH_FMT_DOUBLE,&bytes,&count,data());
        if (status==PDH_MORE_DATA && bytes && bytes<=32*1024*1024) {
            buffer.resize(bytes);
            status=PdhGetFormattedCounterArrayW(counter,PDH_FMT_DOUBLE,&bytes,&count,data());
        }
        if (status!=ERROR_SUCCESS) return;
        for (DWORD i=0;i<count;++i) {
            const auto& item=data()[i];
            if (item.szName && valid(item.FmtValue)) accept(item.szName,item.FmtValue.doubleValue);
        }
    }
public:
    const unsigned mask;
    explicit Counters(unsigned enabled):mask(enabled) {
        if (!(mask&(Vram|Cpu|Gpu)) || PdhOpenQueryW(nullptr,0,&query)!=ERROR_SUCCESS) return;
        auto add=[&](unsigned flag,PCWSTR path,PDH_HCOUNTER& counter) {
            if ((mask&flag) && PdhAddEnglishCounterW(query,path,0,&counter)!=ERROR_SUCCESS) counter=nullptr;
        };
        add(Cpu,LR"(\Processor Information(_Total)\% Processor Time)",cpu);
        add(Gpu,LR"(\GPU Engine(*)\Utilization Percentage)",gpu);
        add(Vram,LR"(\GPU Adapter Memory(*)\Dedicated Usage)",memory);
    }
    Counters(const Counters&)=delete;
    ~Counters() { if (query) PdhCloseQuery(query); }

    Sample collect() {
        Sample sample;
        MEMORYSTATUSEX info{};
        info.dwLength=sizeof(info);
        if ((mask&Ram) && GlobalMemoryStatusEx(&info)) {
            sample.ram=double(info.ullTotalPhys-info.ullAvailPhys);
            sample.ramTotal=double(info.ullTotalPhys);
        }
        if (!query || PdhCollectQueryData(query)!=ERROR_SUCCESS) return sample;
        PDH_FMT_COUNTERVALUE value{};
        if (cpu && PdhGetFormattedCounterValue(cpu,PDH_FMT_DOUBLE,nullptr,&value)==ERROR_SUCCESS && valid(value))
            sample.cpu=std::min(100.,value.doubleValue);
        Engines engines;
        values(gpu,[&](PCWSTR name,double usage){engines.add(name,usage);});
        sample.gpu=engines.busiest;
        values(memory,[&](PCWSTR,double bytes){sample.vram=std::max(0.,sample.vram)+bytes;});
        return sample;
    }
};

inline std::wstring format(const Sample& s,unsigned mask) {
    std::wstring result;
    auto append=[&](const wchar_t* name,double value,bool memory,double total=-1) {
        if (!result.empty()) result+=L"    ";
        result+=name;
        result+=L" ";
        if (value<0) { result+=L"—"; return; }
        wchar_t text[64];
        constexpr double gib=1073741824.;
        if (total>=0) swprintf_s(text,L"%.1f/%.1f GiB",value/gib,total/gib);
        else if (memory) swprintf_s(text,L"%.1f GiB",value/gib);
        else swprintf_s(text,L"%.0f%%",value);
        result+=text;
    };
    if (mask&Ram) append(L"RAM",s.ram,true,s.ramTotal);
    if (mask&Vram) append(L"VRAM",s.vram,true);
    if (mask&Cpu) append(L"CPU",s.cpu,false);
    if (mask&Gpu) append(L"GPU",s.gpu,false);
    return result;
}
} // namespace monitor
