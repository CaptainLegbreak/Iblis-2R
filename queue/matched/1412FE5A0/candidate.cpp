// iblis: std:c++17
// Refreshes the attached state (resets its text, stamps the time in microseconds and seconds, clears its index), then invokes every listener with the argument.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct State_1412991F0
{
    char pad00[0xA8];
    unsigned int nFlags;        // 0xA8
    int nTimestamp;             // 0xAC
    int nIndex;                 // 0xB0
    char padB4[0x180 - 0xB4];
    long long nMicros;          // 0x180
};

struct Owner_1412991F0
{
    State_1412991F0* pState;
};

struct StringView_1412991F0
{
    const char* pText;
    unsigned long long nLength;
};

void* sub_00000001412991F0(Owner_1412991F0* pThis);   // 0x00000001412991F0
// iblis: differs LTCG dropped the text argument at this call site (no rdx setup in the original)

inline long long Nanos_1412FE5A0(const D2FileTimeStrc& ft)
{
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    return static_cast<long long>((time.qwValue - 0x19DB1DED53E8000ULL) * 100);
}

struct Text_1412FE5A0
{
    Owner_1412991F0 tOwner;     // 0x00
    char _pad08[0x10 - 0x08];
    State_1412991F0* pState;    // 0x10
};

struct Item_1412FE5A0
{
    char _pad0[0x10];
    Text_1412FE5A0 tText;       // 0x10
};

// FILETIME to unix seconds, as in verified 1412991F0.
inline int NowSeconds_1412FE5A0()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

struct Listener_1412FE5A0
{
    virtual void Slot0();
    virtual void Invoke(void* pArg);
};

struct Function_1412FE5A0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Listener_1412FE5A0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Listener_1412FE5A0*)(nValue & ~1ull) : (Listener_1412FE5A0*)this;
    }
};

struct Object_1412FE5A0
{
    char _pad0[0x30];
    Item_1412FE5A0* pItem;                  // 0x30
    char _pad38[0xC0 - 0x38];
    Function_1412FE5A0* pListeners;         // 0xC0
    unsigned long long nListeners;          // 0xC8

    void sub_00000001412FE5A0(void* pArg);
};

// 0x00000001412FE5A0
void Object_1412FE5A0::sub_00000001412FE5A0(void* pArg)
{
    D2FileTimeStrc ft;
    if (pItem)
    {
        Text_1412FE5A0* pText = &pItem->tText;
        sub_00000001412991F0(&pText->tOwner);
        g_0000000141C2D868(&ft);
        const long long nMicros = Nanos_1412FE5A0(ft) / 1000;
        State_1412991F0* pState = pText->pState;
        if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
            GetCurrentThreadId();
        pText->pState->nMicros = nMicros;
        pText->pState->nIndex = -1;
        pText->pState->nTimestamp = NowSeconds_1412FE5A0();
    }
    for (Function_1412FE5A0* p = pListeners, *pEnd = pListeners + nListeners; p != pEnd; ++p)
        p->Get()->Invoke(pArg);
}
