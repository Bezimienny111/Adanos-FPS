// SPDX-License-Identifier: MPL-2.0
#include "Counters.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace monitor;
    Engines engines;
    engines.add(L"pid_1_luid_0x0_0x1_phys_0_eng_0_engtype_3D",40);
    engines.add(L"pid_2_luid_0x0_0x1_phys_0_eng_0_engtype_3D",31);
    engines.add(L"pid_3_luid_0x0_0x1_phys_0_eng_1_engtype_Copy",50);
    engines.add(L"pid_4_luid_0x0_0x2_phys_0_eng_0_engtype_3D",65);
    engines.add(L"unknown",99);
    assert(engines.busiest==71);
    assert(format({},Gpu)==L"GPU —" && format({},0).empty());
    assert(format(Counters(Ram).collect(),Ram).find(L"GiB")!=std::wstring::npos);
    Counters all(Ram|Vram|Cpu|Gpu);
    all.collect();
    Sleep(1050);
    auto s=all.collect();
    assert(s.ram>0 && s.ram<=s.ramTotal && s.cpu<=100 && s.gpu<=100);
    wprintf(L"%ls\n",format(s,all.mask).c_str());
    for (unsigned mask=0;mask<16;++mask) {
        const auto text=format(s,mask);
        assert((text.find(L"GPU")!=text.npos)==bool(mask&Gpu));
        assert((text.find(L"CPU")!=text.npos)==bool(mask&Cpu));
        assert((text.find(L"VRAM")!=text.npos)==bool(mask&Vram));
        assert(text.starts_with(L"RAM")==bool(mask&Ram));
    }
}
