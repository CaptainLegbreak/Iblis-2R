struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union D2LargeTimeStrc
{
    struct
    {
        unsigned int dwLow;
        unsigned int dwHigh;
    };
    unsigned long long qwValue;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000

// An entitlement: its name and when it expires (seconds, 0 for never).
struct Entry_140B8A330
{
    const char* pName;                  // 0x00
    unsigned long long nNameLength;     // 0x08
    char aUnk10[0x18];
    unsigned long long nExpires;        // 0x28
};

struct Entries_140B8A330
{
    Entry_140B8A330* pData;
    unsigned long long nSize;
};

inline long long NowSeconds_140B8A330()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    long long nNanoseconds = (long long)(time.qwValue * 100 + 0x5e6684f4b3960000ull);
    return nNanoseconds / 1000000000;
}

// How many "char-slot..." entitlements have not expired.
// 0x0000000140B8A330
int sub_0000000140B8A330()
{
    Registry_140B8B7B0* pManager = sub_0000000140B8B7B0();
    const unsigned long long nNow = NowSeconds_140B8A330();
    const Entries_140B8A330* pEntries = (const Entries_140B8A330*)((char*)pManager + 0x508688);
    const Entry_140B8A330* p = pEntries->pData;
    const Entry_140B8A330* pEnd = p + pEntries->nSize;
    unsigned long long nCount = 0;
    for (; p != pEnd; ++p)
    {
        if (sub_000000014005F000(p->pName, p->nNameLength, "char-slot", 0, 9) == 0 && (!p->nExpires || p->nExpires > nNow))
            ++nCount;
    }
    return (int)nCount;
}
