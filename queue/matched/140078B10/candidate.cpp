// Back to the title screen: without the UI (or while it is shutting down) it asks the window to close; otherwise it
// tells the panel manager to open the title screen panel as an exclusive panel.
struct HWND__;
extern "C" __declspec(dllimport) int PostMessageW(HWND__* hWnd, unsigned int nMessage, unsigned long long wParam, long long lParam);
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern HWND__* g_0000000141EF6E20; // 0x0000000141EF6E20
extern int g_0000000141EC1668; // 0x0000000141EC1668
extern int g_00000001419D40E4; // 0x00000001419D40E4
extern int g_0000000141EC1664; // 0x0000000141EC1664

// 0x0000000140078B10
void sub_0000000140078B10()
{
    if (g_0000000141EF6910 && !g_0000000141EF6910->bClosing)
    {
        g_0000000141EC1668 = 2;
        g_00000001419D40E4 = 0;
        PostMessageW(g_0000000141EF6E20, 0x112, 0xF060, 0);
        g_0000000141EC1664 = 1;
        return;
    }
    auto action = sub_00000001400649B0("penExclusivePanel", 0xaf64024c86022d1eull);
    auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "TitleScreenPanel", 0x11);
    m.flag = true;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
