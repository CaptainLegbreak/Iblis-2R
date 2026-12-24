union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern int g_0000000141CF2414;   // 0x0000000141CF2414
struct Kind_140476A80 { char aData[0xA8]; };
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80
extern unsigned long long g_0000000141E076C0;   // 0x0000000141E076C0

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Dispatches the message through the UI manager and frees its data.
inline void Send_1405E59C0(Message* pMessage)
{
    if (g_0000000141E076A8)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

// Goes to the front end: opens the main menu and its tooltips, and notes the time for the online kind.
// 0x00000001405E59C0
void sub_00000001405E59C0()
{
    g_0000000141DEBB2C = g_0000000141DCF25F == 0;
    auto action1 = sub_000000014005FAB0("oFrontEnd", 0xaf64094c86023903ull);
    auto target1 = sub_000000014005FAB0("rontEndNavigation", 0xaf63fb4c86022139ull);
    Message m1;
    m1.data = nullptr;
    m1.flag = true;
    m1.target = target1;
    m1.action = action1;
    Send_1405E59C0(&m1);

    auto action2 = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
    auto target2 = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m2;
    m2.data = nullptr;
    m2.flag = true;
    m2.target = target2;
    m2.action = action2;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m2), "TooltipsPanel", 0xe);
    m2.flag = true;
    Send_1405E59C0(&m2);

    auto action3 = sub_000000014005FAB0("penExclusivePanel", 0xaf64024c86022d1eull);
    auto target3 = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m3;
    m3.data = nullptr;
    m3.flag = true;
    m3.target = target3;
    m3.action = action3;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m3), "MainMenuPanel", 0xe);
    m3.flag = true;
    Send_1405E59C0(&m3);

    if (sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]) == 4 && !g_0000000141E076C0)
        g_0000000141E076C0 = TIME_GetNanoseconds();
}
