unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Widget
{
    char aUnk00[0x51];
    bool visible;                           // 0x51
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Instance_1415BB0D0
{
    char aUnk00[0x14];
    bool bLoading;                          // 0x14
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Manager_C84210
{
    char aUnk00[0x18];
    unsigned long long nLoadStart;          // 0x18
};
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
void sub_00000001400A23B0();   // 0x00000001400A23B0

extern int g_0000000141ECE2D0;   // 0x0000000141ECE2D0
extern int g_0000000141D6829C;   // 0x0000000141D6829C
static bool g_0000000141EDB053;   // 0x0000000141EDB053
static int g_0000000141ED9F30;   // 0x0000000141ED9F30
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A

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

// Dispatches the message through the UI manager and frees its data.
inline void Send_1400A1F30(Message* pMessage)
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

// Starts a loading screen: resets the load state, opens the load screen panel, stamps the start time and records
// whether the panel is showing.
// 0x00000001400A1F30
void sub_00000001400A1F30()
{
    sub_00000001400A23B0();
    g_0000000141ECE2D0 = 0;
    sub_000000014085BA30()->bLoading = true;
    auto action = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
    auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "LoadScreenPanel", 0x10);
    m.flag = true;
    Send_1400A1F30(&m);
    unsigned long long nNow = TIME_GetNanoseconds();
    sub_0000000140C84210()->nLoadStart = nNow;
    g_0000000141EDB053 = g_0000000141D6829C != 0;
    g_0000000141ED9F30 = 0;
    Widget* pPanel;
    if (g_0000000141EF6910 && (pPanel = sub_000000014068FC60(g_0000000141EF6910, "LoadScreenPanel")) != nullptr && pPanel->visible)
        _InterlockedExchange8((char volatile*)&g_0000000141E28F1A, 1);
    else
        _InterlockedExchange8((char volatile*)&g_0000000141E28F1A, 0);
}
