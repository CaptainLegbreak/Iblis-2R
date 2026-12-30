struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Constants_140909BD0
{
    float afValues[36];                     // 0x00
};
struct Water_140909BD0
{
    char a00[0x10];                         // 0x00
    Constants_140909BD0 aConstants[2];      // 0x10
    bool bSecond;                           // 0x130
    char a131[0xF];
};
struct Element_14092CEC0;
struct Entry_140909BD0
{
    unsigned long long nKey;                // 0x00
    unsigned long long n08;                 // 0x08
    Water_140909BD0 tWater;                 // 0x10
};
extern Element_14092CEC0* g_0000000141D63238;   // 0x0000000141D63238
extern unsigned long long g_0000000141D63240;   // 0x0000000141D63240
extern _RTL_SRWLOCK_STUB g_0000000141D63258;   // 0x0000000141D63258
Entry_140909BD0* sub_000000014092CF60(void* pMap, const unsigned long long& nKey);   // 0x000000014092CF60

struct Key
{
    unsigned long long n;                   // 0x00
};
struct Object_140909A20
{
    void* pUnknown00;                       // 0x00
    unsigned long long nKey;                // 0x08
};

inline bool Contains(const unsigned long long& nFind)
{
    Entry_140909BD0* const pTable = (Entry_140909BD0*)g_0000000141D63238;
    Entry_140909BD0* const pEnd = pTable + g_0000000141D63240;
    Entry_140909BD0* pFirst = pTable;
    Entry_140909BD0* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_140909BD0* const pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nFind)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst != pEnd && !(nFind < pFirst->nKey);
}

// Under the lock, copies the constants of a water instance that are in use now; a missing instance is reported and added.
// 0x0000000140909BD0
void sub_0000000140909BD0(Object_140909A20* pWater, Constants_140909BD0** ppConstants)
{
    const unsigned long long nKey = pWater->nKey;
    const unsigned long long nWanted = nKey;
    Constants_140909BD0* const pTo = *ppConstants;
    AcquireSRWLockExclusive(&g_0000000141D63258);
    if (!Contains(nKey))
        sub_0000000140B57020("FluidSystem", 4, "<>", 0, "Constants for a water instance were requested that does not exist in the map, %d instances present in map. Falling back to default constant values.", g_0000000141D63240);
    // nullptr: the callee never reads it, and what the original passes is not known.
    Entry_140909BD0* const pEntry = sub_000000014092CF60(nullptr, (const unsigned long long&)nWanted);
    pEntry->nKey = nKey;
    const bool bSecond = pEntry->tWater.bSecond;
    ReleaseSRWLockExclusive(&g_0000000141D63258);
    *pTo = *(bSecond ? &pEntry->tWater.aConstants[1] : &pEntry->tWater.aConstants[0]);
}
