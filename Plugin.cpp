// SPDX-License-Identifier: MPL-2.0
#include "Plugin.h"
#include "FpsMeter.h"
#include "Counters.h"
#include <mutex>

using namespace adanos;
namespace {
std::atomic<uint64_t> frames{};
unsigned metrics{};
std::wstring caption;

class Sampler {
    std::mutex mutex;
    unsigned requested=0;
    bool stop=false;
    monitor::Sample latest;
    HANDLE worker{},wake{};

    void run() {
        std::optional<monitor::Counters> counters;
        for (;;) {
            unsigned mask;
            {
                std::lock_guard lock(mutex);
                if (stop) return;
                mask=requested;
            }
            if (!mask) counters.reset();
            else {
                if (!counters || counters->mask!=mask) counters.emplace(mask);
                auto result=counters->collect();
                std::lock_guard lock(mutex);
                if (mask==requested) latest=result;
            }
            WaitForSingleObject(wake,mask ? 1000 : INFINITE);
        }
    }
public:
    monitor::Sample read(unsigned mask) {
        std::lock_guard lock(mutex);
        if (mask==requested) return latest;
        requested=mask;
        latest={};
        if (worker) SetEvent(wake);
        else if (mask) {
            if (!wake) wake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
            if (wake) worker=CreateThread(nullptr,0,[](void* context)->DWORD {
                static_cast<Sampler*>(context)->run();
                return 0;
            },this,0,nullptr);
        }
        return latest;
    }
    void close() {
        if (worker) {
            {
                std::lock_guard lock(mutex);
                stop=true;
                SetEvent(wake);
            }
            WaitForSingleObject(worker,INFINITE);
            CloseHandle(worker);
            worker=nullptr;
        }
        if (wake) CloseHandle(wake);
        wake=nullptr;
        stop=false;
        requested=0;
        latest={};
    }
};
Sampler sampler;
HWND hud{};
FpsMeter meter{};
bool ready=false;
bool integrated=false;

LRESULT CALLBACK paint(HWND window,UINT message,WPARAM wp,LPARAM lp) {
    if (message!=WM_PAINT) return DefWindowProcW(window,message,wp,lp);
    PAINTSTRUCT ps{};
    HDC dc=BeginPaint(window,&ps);
    RECT rect{};
    GetClientRect(window,&rect);
    FillRect(dc,&rect,static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    SetBkMode(dc,TRANSPARENT);
    SetTextColor(dc,RGB(255,230,167));
    auto old=SelectObject(dc,GetStockObject(DEFAULT_GUI_FONT));
    DrawTextW(dc,caption.c_str(),-1,&rect,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    SelectObject(dc,old);
    EndPaint(window,&ps);
    return 0;
}

void update(HINSTANCE owner,bool visible,unsigned speed) {
    constexpr wchar_t name[]=L"AdanosFPS";
    if (!owner) {
        sampler.close();
        if (hud) {
            auto instance=reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(hud,GWLP_HINSTANCE));
            DestroyWindow(hud);
            UnregisterClassW(name,instance);
            hud=nullptr;
        }
        ready=false;
        return;
    }
    auto sample=sampler.read(metrics);
    auto now=FpsMeter::Clock::now();
    if (!hud && !integrated) {
        WNDCLASSW cls{};
        cls.hInstance=owner;
        cls.lpfnWndProc=paint;
        cls.lpszClassName=name;
        if (!RegisterClassW(&cls)) return;
        constexpr DWORD style=WS_EX_TOOLWINDOW|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOPMOST;
        hud=CreateWindowExW(style,name,L"",WS_POPUP,0,0,104,23,nullptr,nullptr,owner,nullptr);
        if (!hud) {
            UnregisterClassW(name,owner);
            return;
        }
        SetLayeredWindowAttributes(hud,0,218,LWA_ALPHA);
        meter={now,frames.load()};
    }
    HWND game=GetForegroundWindow();
    DWORD pid{};
    GetWindowThreadProcessId(game,&pid);
    POINT p{16,12};
    if ((!visible && !metrics) || pid!=GetCurrentProcessId() || IsIconic(game) || !ClientToScreen(game,&p)) {
        if (hud && IsWindowVisible(hud)) ShowWindow(hud,SW_HIDE);
        if (integrated) caption.clear();
        meter={now,frames.load()};
        ready=false;
        return;
    }
    static unsigned fps=0;
    if (auto result=meter.sample(now,frames.load())) {
        ready=true;
        fps=*result;
    }
    if (!ready && !metrics) return;
    std::wstring next;
    if (visible && ready) {
        next=std::to_wstring(fps)+L" FPS";
        if (speed>10) next+=L"  "+rateText(speed);
    }
    if (metrics) {
        if (!next.empty()) next+=L"    ";
        next+=monitor::format(sample,metrics);
    }
    if (integrated) {
        caption=std::move(next);
        return;
    }
    static int width=104;
    if (caption!=next) {
        caption=std::move(next);
        HDC dc=GetDC(hud);
        auto old=SelectObject(dc,GetStockObject(DEFAULT_GUI_FONT));
        SIZE size{};
        GetTextExtentPoint32W(dc,caption.c_str(),int(caption.size()),&size);
        SelectObject(dc,old);
        ReleaseDC(hud,dc);
        width=std::max(104,int(size.cx)+18);
        InvalidateRect(hud,nullptr,FALSE);
    }
    RECT rect{};
    GetWindowRect(hud,&rect);
    if (!IsWindowVisible(hud) || rect.left!=p.x || rect.top!=p.y || rect.right-rect.left!=width)
        SetWindowPos(hud,HWND_TOPMOST,p.x,p.y,width,23,SWP_SHOWWINDOW|SWP_NOACTIVATE);
}
}

extern "C" __declspec(dllexport) const wchar_t* GetAdanosFpsTextV1(bool inFrame) {
    if (integrated!=inFrame) {
        integrated=inFrame;
        if (hud) ShowWindow(hud,SW_HIDE);
        caption.clear();
        meter={FpsMeter::Clock::now(),frames.load()};
        ready=false;
    }
    return caption.c_str();
}

extern "C" __declspec(dllexport) unsigned* GetAdanosMetricsV1() {
    return &metrics;
}

extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=FpsTab,
        .countFrame=[](){frames.fetch_add(1,std::memory_order_relaxed);},.counter=update};
    return &api;
}
