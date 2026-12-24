#include <cstring>

struct Entry_140EDE230
{
    char aUnknown00[0x30];
    const char* szName;                     // 0x30
};
struct EntryView_140EDE230
{
    Entry_140EDE230** pData;             // 0x00
    unsigned int nCount;                    // 0x08

    EntryView_140EDE230(const EntryView_140EDE230& t) : pData(t.pData), nCount(t.nCount) {}
    Entry_140EDE230* operator[](unsigned int nIndex) const { return pData[nIndex]; }
};
struct Registry_140EDE230
{
    char aUnknown00[0x1C];
    unsigned int nFirst;                    // 0x1C
    EntryView_140EDE230 tEntries;        // 0x20
};
struct Index_140EDE230
{
    unsigned int nValue;
    Index_140EDE230(unsigned int n) : nValue(n) {}
};
extern Registry_140EDE230* g_0000000141D1FB68;   // 0x0000000141D1FB68
// iblis: differs the earlier declaration only holds the 64 bits; this function reads the registry behind them
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Class_140EDE230
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140EDE230
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140EDE230* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetOwner(const void* pValue);
};
unsigned char sub_00000001407854A0(Object_140EDE230* pObject, void* pProperty, const void* pValue);   // 0x00000001407854A0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140EDE230::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407854A0(this, pProperty, pValue) != 0;
}

__forceinline unsigned int Length_140EDE230(const char* sz)
{
    unsigned long long n = static_cast<unsigned long long>(-1);
    do
        ++n;
    while (sz[n]);
    return static_cast<unsigned int>(n);
}
__forceinline bool Same_140EDE230(const char* szFirst, unsigned int nFirst, const char* szSecond, unsigned int nSecond)
{
    if (nFirst != nSecond)
        return false;
    const int nOrder = memcmp(szFirst, szSecond, nSecond);
    return nOrder == 0;
}
__forceinline Index_140EDE230 Find_140EDE230(EntryView_140EDE230 tEntries, const char* szName, unsigned int nLength)
{
    const EntryView_140EDE230& tView = tEntries;
    for (unsigned int nIndex = 0; nIndex < tView.nCount; ++nIndex)
    {
        const Entry_140EDE230* pEntry = tView[nIndex];
        if (pEntry->szName)
        {
            if (Same_140EDE230(szName, nLength, pEntry->szName, Length_140EDE230(pEntry->szName)))
                return nIndex;
        }
    }
    return g_0000000141C48F60;
}
// 0x0000000140F37990's lookup, inlined here: the registry's first index plus the name's place, or the invalid one when it isn't there.
__forceinline unsigned int Lookup_140EDE230(const char* szName, unsigned int nLength)
{
    const Registry_140EDE230* pRegistry = g_0000000141D1FB68;
    return pRegistry->nFirst + Find_140EDE230(pRegistry->tEntries, szName, nLength).nValue;
}

// Sets the property "Owner", whose index is looked up the first time.
// 0x0000000140EDE230
bool Object_140EDE230::SetOwner(const void* pValue)
{
    static const unsigned int s_nIndex = Lookup_140EDE230("Owner", 5);
    return SetByIndex(s_nIndex, pValue);
}
