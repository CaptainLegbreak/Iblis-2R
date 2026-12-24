unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

typedef void (*Hook_14065D730)(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5);
extern int g_0000000141C817C0;   // 0x0000000141C817C0
extern void* g_0000000141C817B8;   // 0x0000000141C817B8
extern bool g_0000000141E076D9;   // 0x0000000141E076D9
extern bool g_0000000141DD235F;   // 0x0000000141DD235F
void sub_000000014007ACB0(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4);   // 0x000000014007ACB0

inline void GoExit_14065D730()
{
    g_0000000141E076D9 = true;
    g_0000000141DD235F = true;
    auto target = sub_000000014005FAB0("rontEndNavigation", 0xaf63fb4c86022139ull);
    auto action = sub_000000014005FAB0("oExit", 0xaf64094c86023903ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
}

// 0x000000014065D730
void sub_000000014065D730(void* pWindow, unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5)
{
    if (!g_0000000141C817C0)
        return;
    if (Hook_14065D730 pfnHook = (Hook_14065D730)g_0000000141C817B8)
    {
        pfnHook(nMsg, wParam, lParam, p4, p5);
        return;
    }
    if (nMsg == 6)
        GoExit_14065D730();
    else
        sub_000000014007ACB0(nMsg, wParam, lParam, p4);
}
