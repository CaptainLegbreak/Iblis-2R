struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
union ULARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned long long QuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

void sub_00000001413268F0(void* pSource, int* pValue);   // 0x00000001413268F0
void sub_0000000141320D30(int* pValue, void* pBuffer, int nCount);   // 0x0000000141320D30

// The current time in seconds since 1970.
static __forceinline long long UnixSeconds_141328E70()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nNanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return nNanos / 1000000000ll;
}

struct State_141328E70
{
    char _unk0x00[0xAC];
    int nUpdated;                           // 0xAC  unix seconds of the last update
    int nB0;                                // 0xB0
    char _unk0xB4[4];
    char aBuffer[0x120 - 0xB8];             // 0xB8
    int nCount;                             // 0x120
    char _unk0x124[0x17C - 0x124];
    int nValue;                             // 0x17C
};

struct Updater_141328E70
{
    char _unk0x00[8];
    State_141328E70* pState;                // 0x08

    void sub_0000000141328E70(void* pSource);
};

// Reads the new value from the source, applies it to the state's buffer, resets +0xB0 and stamps the time
// (seconds since 1970).
// 0x0000000141328E70
void Updater_141328E70::sub_0000000141328E70(void* pSource)
{
    {
        int nValue = 0;
        sub_00000001413268F0(pSource, &nValue);
        pState->nValue = nValue;
    }
    sub_0000000141320D30(&pState->nValue, pState->aBuffer, pState->nCount);
    pState->nB0 = -1;
    pState->nUpdated = (int)UnixSeconds_141328E70();
}
