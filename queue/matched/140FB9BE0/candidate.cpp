#include <cstring>

struct Entry_140FB9BE0
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_140FB9BE0
{
    Entry_140FB9BE0** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_140FB9BE0(const EntryView_140FB9BE0& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_140FB9BE0* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_140FB9BE0
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_140FB9BE0 tEntries;        // 0x20
};
struct Index_140FB9BE0
{
    unsigned int nValue;
    Index_140FB9BE0(unsigned int n) : nValue(n) {}
};
extern Registry_140FB9BE0* g_0000000141E0F0A8;   // 0x0000000141E0F0A8
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Class_140FB9BE0
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FB9BE0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FB9BE0* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetValuesB4(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FB9BE0* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140FB9BE0::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407F65C0(this, pProperty, pValue) != 0;
}

__forceinline unsigned int Length_140FB9BE0(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline Index_140FB9BE0 Find_140FB9BE0(EntryView_140FB9BE0 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_140FB9BE0& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_140FB9BE0* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            const unsigned int nEntryLength = Length_140FB9BE0(pEntry->szName);
            if (nEntryLength == nLength && !memcmp(szName, pEntry->szName, nEntryLength))
                return nIndex;
        }
    }
    return g_0000000141D38140;
}
// 0x0000000140FBBC60's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_140FB9BE0(const char* szName, unsigned int nLength)
{
    const Registry_140FB9BE0* pRegistry = g_0000000141E0F0A8;
    return pRegistry->nFirst + Find_140FB9BE0(pRegistry->tEntries, szName, nLength).nValue;
}

// Sets the property "ValuesB4", whose index is looked up the first time.
// 0x0000000140FB9BE0
bool Object_140FB9BE0::SetValuesB4(const void* pValue)
{
    static const unsigned int s_nIndex = Lookup_140FB9BE0("ValuesB4", 8);
    return SetByIndex(s_nIndex, pValue);
}
