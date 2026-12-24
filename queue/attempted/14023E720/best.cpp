struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;            // 0x00
    unsigned long dwHighDateTime;           // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

union D2LargeTimeStrc
{
    struct
    {
        unsigned long dwLow;                // 0x00
        unsigned long dwHigh;               // 0x04
    };
    unsigned long long qwValue;             // 0x00
};

// The stash service inside the registry.
class StashService_14023E720
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual unsigned char IsLocal();        // +0x20, bit 0
    virtual bool IsOnline();                // +0x28
    virtual int GetTabCount();              // +0x30
};

// A stash entry: its name, then when it expires (0 for never).
struct StashEntry_14023E720
{
    const char* pName;                      // 0x00
    unsigned long long nNameSize;           // 0x08
    char aUnk10[0x28 - 0x10];
    unsigned long long nExpires;            // 0x28, seconds since 1970
};

struct Registry_14023E720
{
    char aUnk000000[0x5085B8];
    StashService_14023E720 tService;        // 0x5085B8
    char aUnk5085C0[0x508688 - 0x5085C0];
    StashEntry_14023E720* pEntries;         // 0x508688
    unsigned long long nEntries;            // 0x508690
};

// Counts the stash tabs: three, plus two more in mode 3, plus the shared tabs that have not expired (local stash)
// or the service's own count.
// 0x000000014023E720
int sub_000000014023E720(D2FileTimeStrc tFileTime)
{
    int nTabs;
    if (((Registry_14023E720*)sub_0000000140B8B7B0())->tService.IsLocal() & 1)
    {
        Registry_14023E720* pRegistry = (Registry_14023E720*)sub_0000000140B8B7B0();
        g_0000000141C2D868(&tFileTime);
        D2LargeTimeStrc tTime;
        tTime.dwHigh = tFileTime.dwHighDateTime;
        tTime.dwLow = tFileTime.dwLowDateTime;
        const long long nNow = (long long)(tTime.qwValue * 100 + 0x5E6684F4B3960000ull) / 1000000000;
        nTabs = 0;
        StashEntry_14023E720* pEnd = pRegistry->pEntries + pRegistry->nEntries;
        for (StashEntry_14023E720* pEntry = pRegistry->pEntries; pEntry != pEnd; ++pEntry)
        {
            if (sub_000000014005F000(pEntry->pName, pEntry->nNameSize, "stash-tab", 0, 9) == 0
                && (!pEntry->nExpires || pEntry->nExpires > (unsigned long long)nNow))
                ++nTabs;
        }
    }
    else if (((Registry_14023E720*)sub_0000000140B8B7B0())->tService.IsOnline())
    {
        nTabs = ((Registry_14023E720*)sub_0000000140B8B7B0())->tService.GetTabCount();
    }
    else
    {
        nTabs = 0;
    }
    int nExtra = 0;
    if (g_0000000141C78ABF == 3)
        nExtra = 2;
    return nExtra + 3 + nTabs;
}
