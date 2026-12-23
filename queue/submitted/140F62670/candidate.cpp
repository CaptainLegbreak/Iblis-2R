#include <cstring>

struct Entry_140F62670
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_140F62670
{
    Entry_140F62670** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_140F62670(const EntryView_140F62670& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_140F62670* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_140F62670
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_140F62670 tEntries;        // 0x20
};
struct Index_140F62670
{
    unsigned int nValue;
    Index_140F62670(unsigned int n) : nValue(n) {}
};
extern Registry_140F62670* g_0000000141E0ED90;   // 0x0000000141E0ED90
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Class_140F62670
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140F62670
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140F62670* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetConnectedPins(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140F62670* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140F62670::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407F65C0(this, pProperty, pValue) != 0;
}

__forceinline unsigned int Length_140F62670(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline bool Same_140F62670(const char* szFirst, unsigned int nFirst, const char* szSecond, unsigned int nSecond)
{
    if (nFirst != nSecond)
        return false;
    const int nOrder = memcmp(szFirst, szSecond, nSecond);
    return nOrder == 0;
}
__forceinline Index_140F62670 Find_140F62670(EntryView_140F62670 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_140F62670& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_140F62670* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            if (Same_140F62670(szName, nLength, pEntry->szName, Length_140F62670(pEntry->szName)))
                return nIndex;
        }
    }
    return g_0000000141D38140;
}
// 0x0000000140FBBC60's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_140F62670(const char* szName, unsigned int nLength)
{
    const Registry_140F62670* pRegistry = g_0000000141E0ED90;
    return pRegistry->nFirst + Find_140F62670(pRegistry->tEntries, szName, nLength).nValue;
}

// Sets the property "ConnectedPins", whose index is looked up the first time.
// 0x0000000140F62670
bool Object_140F62670::SetConnectedPins(const void* pValue)
{
    static const unsigned int s_nIndex = Lookup_140F62670("ConnectedPins", 13);
    return SetByIndex(s_nIndex, pValue);
}
