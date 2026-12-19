struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

// Milliseconds since 1970 from the system clock, truncated to 32 bits.
inline int NowMilliseconds_1413A9360()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (int)(nanos / 1000000ll);
}

// The predicate handed to the expiry walk: captures the current time by reference.
struct ExpiryCheck_1413A9360
{
    int* pNow;
};

struct Timers_1413A9360
{
    char _unk0x00[0x1B8];
    void* pNext;            // 0x1B8
    char aList[0x10];       // 0x1C0
    void* pFirst;           // 0x1D0
};

void sub_00000001413A87B0(void* pList, ExpiryCheck_1413A9360* pCheck);   // 0x00000001413A87B0

struct Owner_1413A9360
{
    void* pVtbl;                // 0x00
    Timers_1413A9360* pTimers;  // 0x08
};

// Drops expired entries; returns whether any remain, clearing the next-entry pointer when none do.
// 0x00000001413A9360
bool sub_00000001413A9360(Owner_1413A9360* pOwner)
{
    int nNow = NowMilliseconds_1413A9360();
    ExpiryCheck_1413A9360 tCheck = { &nNow };
    sub_00000001413A87B0(pOwner->pTimers->aList, &tCheck);
    Timers_1413A9360* pTimers = pOwner->pTimers;
    if (pTimers->pFirst == nullptr)
    {
        pTimers->pNext = nullptr;
        return false;
    }
    return true;
}
