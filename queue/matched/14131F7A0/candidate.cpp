extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct StringView_14131F7A0
{
    const char* pText;
    unsigned long long nLength;
};

struct State_14131F7A0
{
    char pad00[0xA8];
    unsigned int nFlags;        // 0xA8
    int nTimestamp;             // 0xAC
    int nIndex;                 // 0xB0
    char padB4[0x1A0 - 0xB4];
    char tText[0x20];           // 0x1A0
};

struct Owner_14131F7A0
{
    State_14131F7A0* pState;
};

// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
inline int NowSeconds_14131F7A0()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

// Sets the text, clears the index, stamps the time and returns the text.
// 0x000000014131F7A0
void* sub_000000014131F7A0(Owner_14131F7A0* pThis, StringView_14131F7A0 tText)
{
    State_14131F7A0* pState = pThis->pState;
    if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    ((String_140035890*)(pThis->pState->tText))->assign(tText.pText, tText.nLength);
    pThis->pState->nIndex = -1;
    pThis->pState->nTimestamp = NowSeconds_14131F7A0();
    return pThis->pState->tText;
}
