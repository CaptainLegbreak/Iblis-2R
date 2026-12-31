struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Object_141075C40;
void sub_0000000141075C40(Object_141075C40* pObject);   // 0x0000000141075C40

struct Callable_141075FA0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};

// A callable kept in place, or on the heap when the low bit is set.
union Function_141075FA0
{
    unsigned char bHeap : 1;
    unsigned long long nTagged;
    char aInline[0x28];

    __forceinline Callable_141075FA0* Get()
    {
        return bHeap ? (Callable_141075FA0*)(nTagged & ~1ull) : (Callable_141075FA0*)this;
    }
};

// Nanoseconds since 1970.
struct Time_141075FA0
{
    long long n;

    __forceinline explicit Time_141075FA0(long long nValue) : n(nValue) {}
    __forceinline long long Count() const { return n; }
};

struct Timer_141075FA0
{
    void* pVtbl;                            // 0x00
    Function_141075FA0 tFunction;           // 0x08
    long long nDue;                         // 0x30  nanoseconds since 1970
    long long nInterval;                    // 0x38
    bool bRepeat;                           // 0x40
};

struct Owner_141075FA0
{
    char unk0x00[0x48];
    Timer_141075FA0* pTimer;                // 0x48
    volatile bool bBusy;                    // 0x50  written with xchg at 0x141075F81
};

static __forceinline Time_141075FA0 Now(D2FileTimeStrc& ft)
{
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    return Time_141075FA0((long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull));
}

// Three-way comparison of two times.
static __forceinline int Compare(long long a, long long b)
{
    return a < b ? -1 : a > b ? 1 : 0;
}

// Runs the owner's timer when it is due, then sets the next time or, for a timer that doesn't repeat, drops it.
// 0x0000000141075FA0
void sub_0000000141075FA0(Owner_141075FA0* pOwner)
{
    if (pOwner->bBusy)
        return;
    Timer_141075FA0* pTimer = pOwner->pTimer;
    if (!pTimer->tFunction.Get())
        return;
    D2FileTimeStrc ft;
    if (Compare(Now(ft).Count(), pTimer->nDue) <= 0)
        return;
    pTimer->tFunction.Get()->Call();
    if (pTimer->bRepeat)
        pTimer->nDue = pTimer->nInterval + Now(ft).Count();
    else
        sub_0000000141075C40(reinterpret_cast<Object_141075C40*>(pTimer));
}
