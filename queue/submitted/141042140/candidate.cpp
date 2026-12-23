#include <cstring>

struct Entry_141042140
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_141042140
{
    Entry_141042140** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_141042140(const EntryView_141042140& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_141042140* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_141042140
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_141042140 tEntries;        // 0x20
};
struct Index_141042140
{
    unsigned int nValue;
    Index_141042140(unsigned int n) : nValue(n) {}
};
extern Registry_141042140* g_0000000141E0F1E0;   // 0x0000000141E0F1E0
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141D38140;   // 0x0000000141D38140

__forceinline unsigned int Length_141042140(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline bool Same_141042140(const char* szFirst, unsigned int nFirst, const char* szSecond, unsigned int nSecond)
{
    if (nFirst != nSecond)
        return false;
    const int nOrder = memcmp(szFirst, szSecond, nSecond);
    return nOrder == 0;
}
__forceinline Index_141042140 Find_141042140(EntryView_141042140 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_141042140& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_141042140* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            if (Same_141042140(szName, nLength, pEntry->szName, Length_141042140(pEntry->szName)))
                return nIndex;
        }
    }
    return g_0000000141D38140;
}
// 0x0000000140FBBC60's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_141042140(const char* szName, unsigned int nLength)
{
    const Registry_141042140* pRegistry = g_0000000141E0F1E0;
    return pRegistry->nFirst + Find_141042140(pRegistry->tEntries, szName, nLength).nValue;
}

// The index of the property "FloatValues", looked up the first time.
// 0x0000000141042140
unsigned int sub_0000000141042140()
{
    static const unsigned int s_nIndex = Lookup_141042140("FloatValues", 11);
    return s_nIndex;
}
