union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern int g_0000000141DE1624;   // 0x0000000141DE1624
struct Kind_1404C2950 { char aData[0xA8]; };
extern Kind_1404C2950 g_0000000141E29D18[];   // 0x0000000141E29D18
unsigned int sub_00000001404C2950(Kind_1404C2950* pKind);   // 0x00000001404C2950
extern unsigned long long g_0000000141EF6928;   // 0x0000000141EF6928

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Dispatches the message through the UI manager and frees its data.
inline void Send_1406552F0(Message* pMessage)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

// Goes to the front end: opens the main menu and its tooltips, and notes the time for the online kind.
// 0x00000001406552F0
void sub_00000001406552F0()
{
    g_0000000141EDADCC = g_0000000141EBE4B7 == 0;
    auto action1 = sub_00000001400649B0("oFrontEnd", 0xaf64094c86023903ull);
    auto target1 = sub_00000001400649B0("rontEndNavigation", 0xaf63fb4c86022139ull);
    Message m1;
    m1.data = nullptr;
    m1.flag = true;
    m1.target = target1;
    m1.action = action1;
    Send_1406552F0(&m1);

    auto action2 = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
    auto target2 = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m2;
    m2.data = nullptr;
    m2.flag = true;
    m2.target = target2;
    m2.action = action2;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m2), "TooltipsPanel", 0xe);
    m2.flag = true;
    Send_1406552F0(&m2);

    auto action3 = sub_00000001400649B0("penExclusivePanel", 0xaf64024c86022d1eull);
    auto target3 = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m3;
    m3.data = nullptr;
    m3.flag = true;
    m3.target = target3;
    m3.action = action3;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m3), "MainMenuPanel", 0xe);
    m3.flag = true;
    Send_1406552F0(&m3);

    if (sub_00000001404C2950(&g_0000000141E29D18[(unsigned int)g_0000000141DE1624]) == 4 && !g_0000000141EF6928)
        g_0000000141EF6928 = TIME_GetNanoseconds();
}
