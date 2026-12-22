// iblis: std:c++17
// Refreshes the attached state (resets its text, stamps the time in microseconds and seconds, clears its index), then invokes every listener with the argument.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_14131F7A0
{
    char pad00[0xA8];
    unsigned int nFlags;        // 0xA8
    int nTimestamp;             // 0xAC
    int nIndex;                 // 0xB0
    char padB4[0x180 - 0xB4];
    long long nMicros;          // 0x180
};

struct Owner_14131F7A0
{
    State_14131F7A0* pState;
};

struct StringView_14131F7A0
{
    const char* pText;
    unsigned long long nLength;
};

void* sub_000000014131F7A0(Owner_14131F7A0* pThis);   // 0x000000014131F7A0
// iblis: differs LTCG dropped the text argument at this call site (no rdx setup in the original)

inline long long Nanos_14138D4A0(const D2FileTimeStrc& ft)
{
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    return static_cast<long long>((time.qwValue - 0x19DB1DED53E8000ULL) * 100);
}

struct Text_14138D4A0
{
    Owner_14131F7A0 tOwner;     // 0x00
    char _pad08[0x10 - 0x08];
    State_14131F7A0* pState;    // 0x10
};

struct Item_14138D4A0
{
    char _pad0[0x10];
    Text_14138D4A0 tText;       // 0x10
};

// FILETIME to unix seconds, as in verified 14131F7A0.
inline int NowSeconds_14138D4A0()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

struct Listener_14138D4A0
{
    virtual void Slot0();
    virtual void Invoke(void* pArg);
};

struct Function_14138D4A0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Listener_14138D4A0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Listener_14138D4A0*)(nValue & ~1ull) : (Listener_14138D4A0*)this;
    }
};

struct Object_14138D4A0
{
    char _pad0[0x30];
    Item_14138D4A0* pItem;                  // 0x30
    char _pad38[0xC0 - 0x38];
    Function_14138D4A0* pListeners;         // 0xC0
    unsigned long long nListeners;          // 0xC8

    void sub_000000014138D4A0(void* pArg);
};

// 0x000000014138D4A0
void Object_14138D4A0::sub_000000014138D4A0(void* pArg)
{
    D2FileTimeStrc ft;
    if (pItem)
    {
        Text_14138D4A0* pText = &pItem->tText;
        sub_000000014131F7A0(&pText->tOwner);
        g_0000000141D1CA40(&ft);
        const long long nMicros = Nanos_14138D4A0(ft) / 1000;
        State_14131F7A0* pState = pText->pState;
        if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141EBD620)
            GetCurrentThreadId();
        pText->pState->nMicros = nMicros;
        pText->pState->nIndex = -1;
        pText->pState->nTimestamp = NowSeconds_14138D4A0();
    }
    for (Function_14138D4A0* p = pListeners, *pEnd = pListeners + nListeners; p != pEnd; ++p)
        p->Get()->Invoke(pArg);
}
