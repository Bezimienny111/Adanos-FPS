#include "Plugin.h"
#include "FpsMeter.h"

using namespace adanos;
namespace {
std::atomic<uint64_t> frames{};
unsigned boost=10;
HWND hud{};
FpsMeter meter{};
bool ready=false;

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
    wchar_t text[32];
    swprintf_s(text,L"%u FPS  %s",unsigned(GetWindowLongPtrW(window,GWLP_USERDATA)),
               boost>10 ? rateText(boost).c_str() : L"");
    DrawTextW(dc,text,-1,&rect,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    SelectObject(dc,old);
    EndPaint(window,&ps);
    return 0;
}


void update(HINSTANCE owner,bool visible,unsigned speed) {
    constexpr wchar_t name[]=L"AdanosFPS";
    if (!owner) {
        if (hud) {
            auto instance=reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(hud,GWLP_HINSTANCE));
            DestroyWindow(hud);
            UnregisterClassW(name,instance);
            hud=nullptr;
        }
        ready=false;
        return;
    }
    boost=speed;
    auto now=FpsMeter::Clock::now();
    if (!hud) {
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
    if (!visible || pid!=GetCurrentProcessId() || IsIconic(game) || !ClientToScreen(game,&p)) {
        if (IsWindowVisible(hud)) ShowWindow(hud,SW_HIDE);
        meter={now,frames.load()};
        ready=false;
        return;
    }
    if (auto fps=meter.sample(now,frames.load())) {
        ready=true;
        SetWindowLongPtrW(hud,GWLP_USERDATA,*fps);
        InvalidateRect(hud,nullptr,FALSE);
    }
    RECT rect{};
    GetWindowRect(hud,&rect);
    if (ready && (!IsWindowVisible(hud) || rect.left!=p.x || rect.top!=p.y))
        SetWindowPos(hud,HWND_TOPMOST,p.x,p.y,0,0,SWP_SHOWWINDOW|SWP_NOACTIVATE|SWP_NOSIZE);
}
}

extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=FpsTab,
        .countFrame=[](){frames.fetch_add(1,std::memory_order_relaxed);},.counter=update};
    return &api;
}
