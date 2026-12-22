struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

void sub_00000001410F9FE0(void* pObject);   // 0x00000001410F9FE0

struct Callable_1410FA340
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};

// A callable kept in place, or on the heap when the low bit is set.
union Function_1410FA340
{
    unsigned char bHeap : 1;
    unsigned long long nTagged;
    char aInline[0x28];

    __forceinline Callable_1410FA340* Get()
    {
        return bHeap ? (Callable_1410FA340*)(nTagged & ~1ull) : (Callable_1410FA340*)this;
    }
};

struct Timer_1410FA340
{
    void* pVtbl;                            // 0x00
    Function_1410FA340 tFunction;           // 0x08
    long long nDue;                         // 0x30  nanoseconds since 1970
    long long nInterval;                    // 0x38
    bool bRepeat;                           // 0x40

    __forceinline bool IsDue(long long nNow) const { return nNow > nDue; }
    __forceinline bool IsDue2(const long long& nNow) const { return nNow > nDue; }
};

struct Owner_1410FA340
{
    char unk0x00[0x48];
    Timer_1410FA340* pTimer;                // 0x48
    volatile bool bBusy;                    // 0x50
};

static __forceinline long long Now(D2FileTimeStrc& ft)
{
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    return (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
}

// Runs the owner's timer when it is due, then sets the next time or, for a timer that doesn't repeat, drops it.
// 0x00000001410FA340
void sub_00000001410FA340(Owner_1410FA340* pOwner)
{
    if (pOwner->bBusy)
        return;
    Timer_1410FA340* pTimer = pOwner->pTimer;
    if (!pTimer->tFunction.Get())
        return;
    D2FileTimeStrc ft;
    if (Now(ft) <= pTimer->nDue)
        return;
    pTimer->tFunction.Get()->Call();
    if (pTimer->bRepeat)
        pTimer->nDue = pTimer->nInterval + Now(ft);
    else
        sub_00000001410F9FE0(pTimer);
}
