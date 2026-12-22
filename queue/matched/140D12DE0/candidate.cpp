union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Widget;
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.

struct Message_140D12DE0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};

struct ItemsPanel_140D12DE0
{
    char pad0x000[0x168];
    unsigned long long nFilteredResetTime;      // 0x168
    unsigned long long nUnfilteredResetTime;    // 0x170
};

// The items panel's message handler: on its own message, records when the filtered or unfiltered timer was reset;
// every message then goes to the widget's handler.
// 0x0000000140D12DE0
void sub_0000000140D12DE0(ItemsPanel_140D12DE0* pThis, Message_140D12DE0* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("howItemsPanelMessage", 0xaf640e4c86024182ull))
    {
        unsigned long long nFiltered = sub_00000001400649B0("esetTimerFiltered", 0xaf640f4c86024335ull);
        unsigned long long nAction = pMessage->nAction;
        if (nAction == nFiltered)
            pThis->nFilteredResetTime = TIME_GetNanoseconds();
        else if (nAction == sub_00000001400649B0("esetTimerUnfiltered", 0xaf640f4c86024335ull))
            pThis->nUnfilteredResetTime = TIME_GetNanoseconds();
    }
    sub_00000001406678E0((Widget*)pThis, pMessage);
}
