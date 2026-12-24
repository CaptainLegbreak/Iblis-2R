unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Widget
{
    char aUnk00[0x51];
    bool visible;                           // 0x51
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Instance_14152C930
{
    char aUnk00[0x14];
    bool bLoading;                          // 0x14
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Manager_C84210
{
    char aUnk00[0x18];
    unsigned long long nLoadStart;          // 0x18
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140091AD0();   // 0x0000000140091AD0

extern int g_0000000141DDEFF8;   // 0x0000000141DDEFF8
extern int g_0000000141C79078;   // 0x0000000141C79078
static bool g_0000000141DEBDE3;   // 0x0000000141DEBDE3
static int g_0000000141DEAC90;   // 0x0000000141DEAC90
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A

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

// Dispatches the message through the UI manager and frees its data.
inline void Send_140091650(Message* pMessage)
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

// Starts a loading screen: resets the load state, opens the load screen panel, stamps the start time and records
// whether the panel is showing.
// 0x0000000140091650
void sub_0000000140091650()
{
    sub_0000000140091AD0();
    g_0000000141DDEFF8 = 0;
    sub_00000001407EA880()->bLoading = true;
    auto action = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "LoadScreenPanel", 0x10);
    m.flag = true;
    Send_140091650(&m);
    unsigned long long nNow = TIME_GetNanoseconds();
    sub_0000000140C088E0()->nLoadStart = nNow;
    g_0000000141DEBDE3 = g_0000000141C79078 != 0;
    g_0000000141DEAC90 = 0;
    Widget* pPanel;
    if (g_0000000141E076A8 && (pPanel = sub_0000000140620140(g_0000000141E076A8, "LoadScreenPanel")) != nullptr && pPanel->visible)
        _InterlockedExchange8((char volatile*)&g_0000000141D39C9A, 1);
    else
        _InterlockedExchange8((char volatile*)&g_0000000141D39C9A, 0);
}
