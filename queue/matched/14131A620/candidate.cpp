struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

// Milliseconds since 1970 from the system clock, truncated to 32 bits.
inline int NowMilliseconds_14131A620()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (int)(nanos / 1000000ll);
}

// The predicate handed to the expiry walk: captures the current time by reference.
struct ExpiryCheck_14131A620
{
    int* pNow;
};

struct Timers_14131A620
{
    char _unk0x00[0x1B8];
    void* pNext;            // 0x1B8
    char aList[0x10];       // 0x1C0
    void* pFirst;           // 0x1D0
};

void sub_0000000141319A70(void* pList, ExpiryCheck_14131A620* pCheck);   // 0x0000000141319A70

struct Owner_14131A620
{
    void* pVtbl;                // 0x00
    Timers_14131A620* pTimers;  // 0x08
};

// Drops expired entries; returns whether any remain, clearing the next-entry pointer when none do.
// 0x000000014131A620
bool sub_000000014131A620(Owner_14131A620* pOwner)
{
    int nNow = NowMilliseconds_14131A620();
    ExpiryCheck_14131A620 tCheck = { &nNow };
    sub_0000000141319A70(pOwner->pTimers->aList, &tCheck);
    Timers_14131A620* pTimers = pOwner->pTimers;
    if (pTimers->pFirst == nullptr)
    {
        pTimers->pNext = nullptr;
        return false;
    }
    return true;
}
