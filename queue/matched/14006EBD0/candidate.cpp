// Back to the title screen: without the UI (or while it is shutting down) it asks the window to close; otherwise it
// tells the panel manager to open the title screen panel as an exclusive panel.
struct HWND__;
extern "C" __declspec(dllimport) int PostMessageW(HWND__* hWnd, unsigned int nMessage, unsigned long long wParam, long long lParam);
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern HWND__* g_0000000141E07BB8; // 0x0000000141E07BB8
extern int g_0000000141DD2390; // 0x0000000141DD2390
extern int g_00000001418E5104; // 0x00000001418E5104
extern int g_0000000141DD238C; // 0x0000000141DD238C

// 0x000000014006EBD0
void sub_000000014006EBD0()
{
    if (g_0000000141E076A8 && !g_0000000141E076A8->bClosing)
    {
        g_0000000141DD2390 = 2;
        g_00000001418E5104 = 0;
        PostMessageW(g_0000000141E07BB8, 0x112, 0xF060, 0);
        g_0000000141DD238C = 1;
        return;
    }
    auto action = sub_000000014005FAB0("penExclusivePanel", 0xaf64024c86022d1eull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "TitleScreenPanel", 0x11);
    m.flag = true;
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
