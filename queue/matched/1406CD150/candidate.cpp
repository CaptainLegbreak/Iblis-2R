unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

typedef void (*Hook_1406CD150)(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5);
extern int g_0000000141D709C8;   // 0x0000000141D709C8
extern void* g_0000000141D709C0;   // 0x0000000141D709C0
extern bool g_0000000141EF6941;   // 0x0000000141EF6941
extern bool g_0000000141EC1637;   // 0x0000000141EC1637
void sub_0000000140089E50(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4);   // 0x0000000140089E50

inline void GoExit_1406CD150()
{
    g_0000000141EF6941 = true;
    g_0000000141EC1637 = true;
    auto target = sub_00000001400649B0("rontEndNavigation", 0xaf63fb4c86022139ull);
    auto action = sub_00000001400649B0("oExit", 0xaf64094c86023903ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
}

// 0x00000001406CD150
void sub_00000001406CD150(void* pWindow, unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5)
{
    if (!g_0000000141D709C8)
        return;
    if (Hook_1406CD150 pfnHook = (Hook_1406CD150)g_0000000141D709C0)
    {
        pfnHook(nMsg, wParam, lParam, p4, p5);
        return;
    }
    if (nMsg == 6)
        GoExit_1406CD150();
    else
        sub_0000000140089E50(nMsg, wParam, lParam, p4);
}
