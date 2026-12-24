#include <cstring>

struct Entry_140F35910
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_140F35910
{
    Entry_140F35910** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_140F35910(const EntryView_140F35910& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_140F35910* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_140F35910
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_140F35910 tEntries;        // 0x20
};
struct Index_140F35910
{
    unsigned int nValue;
    Index_140F35910(unsigned int n) : nValue(n) {}
};
extern Registry_140F35910* g_0000000141D1FE78;   // 0x0000000141D1FE78
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Class_140F35910
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140F35910
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140F35910* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetValuesB4(const void* pValue);
};
unsigned char sub_00000001407854A0(Object_140F35910* pObject, void* pProperty, const void* pValue);   // 0x00000001407854A0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140F35910::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407854A0(this, pProperty, pValue) != 0;
}

__forceinline unsigned int Length_140F35910(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline Index_140F35910 Find_140F35910(EntryView_140F35910 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_140F35910& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_140F35910* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            const unsigned int nEntryLength = Length_140F35910(pEntry->szName);
            if (nEntryLength == nLength && !memcmp(szName, pEntry->szName, nEntryLength))
                return nIndex;
        }
    }
    return g_0000000141C48F60;
}
// 0x0000000140F37990's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_140F35910(const char* szName, unsigned int nLength)
{
    const Registry_140F35910* pRegistry = g_0000000141D1FE78;
    return pRegistry->nFirst + Find_140F35910(pRegistry->tEntries, szName, nLength).nValue;
}

// Sets the property "ValuesB4", whose index is looked up the first time.
// 0x0000000140F35910
bool Object_140F35910::SetValuesB4(const void* pValue)
{
    static const unsigned int s_nIndex = Lookup_140F35910("ValuesB4", 8);
    return SetByIndex(s_nIndex, pValue);
}
