extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct StringView_1412991F0
{
    const char* pText;
    unsigned long long nLength;
};

struct State_1412991F0
{
    char pad00[0xA8];
    unsigned int nFlags;        // 0xA8
    int nTimestamp;             // 0xAC
    int nIndex;                 // 0xB0
    char padB4[0x1A0 - 0xB4];
    char tText[0x20];           // 0x1A0
};

struct Owner_1412991F0
{
    State_1412991F0* pState;
};

// FILETIME to unix seconds, as in verified 141310780 (milliseconds there).
inline int NowSeconds_1412991F0()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

// Sets the text, clears the index, stamps the time and returns the text.
// 0x00000001412991F0
void* sub_00000001412991F0(Owner_1412991F0* pThis, StringView_1412991F0 tText)
{
    State_1412991F0* pState = pThis->pState;
    if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    ((String_1400357E0*)(pThis->pState->tText))->assign(tText.pText, tText.nLength);
    pThis->pState->nIndex = -1;
    pThis->pState->nTimestamp = NowSeconds_1412991F0();
    return pThis->pState->tText;
}
