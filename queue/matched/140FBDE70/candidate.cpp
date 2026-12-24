#include <cstring>

struct Entry_140FBDE70
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_140FBDE70
{
    Entry_140FBDE70** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_140FBDE70(const EntryView_140FBDE70& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_140FBDE70* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_140FBDE70
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_140FBDE70 tEntries;        // 0x20
};
struct Index_140FBDE70
{
    unsigned int nValue;
    Index_140FBDE70(unsigned int n) : nValue(n) {}
};
extern Registry_140FBDE70* g_0000000141D1FFA8;   // 0x0000000141D1FFA8
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141C48F60;   // 0x0000000141C48F60

__forceinline unsigned int Length_140FBDE70(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline bool Same_140FBDE70(const char* szFirst, unsigned int nFirst, const char* szSecond, unsigned int nSecond)
{
    if (nFirst != nSecond)
        return false;
    const int nOrder = memcmp(szFirst, szSecond, nSecond);
    return nOrder == 0;
}
__forceinline Index_140FBDE70 Find_140FBDE70(EntryView_140FBDE70 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_140FBDE70& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_140FBDE70* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            if (Same_140FBDE70(szName, nLength, pEntry->szName, Length_140FBDE70(pEntry->szName)))
                return nIndex;
        }
    }
    return g_0000000141C48F60;
}
// 0x0000000140F37990's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_140FBDE70(const char* szName, unsigned int nLength)
{
    const Registry_140FBDE70* pRegistry = g_0000000141D1FFA8;
    return pRegistry->nFirst + Find_140FBDE70(pRegistry->tEntries, szName, nLength).nValue;
}

// The index of the property "FloatValues", looked up the first time.
// 0x0000000140FBDE70
unsigned int sub_0000000140FBDE70()
{
    static const unsigned int s_nIndex = Lookup_140FBDE70("FloatValues", 11);
    return s_nIndex;
}
