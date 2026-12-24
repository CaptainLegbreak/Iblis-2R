// Looks a name up in the global name table under its lock: an empty name gives "none"; a known name gives its
// stored id; a new one is added by 0x14100A240.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141DCC980;   // 0x0000000141DCC980
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Index_141009D00
{
    int nValue;

    Index_141009D00() {}
    Index_141009D00(int nIndex) : nValue(nIndex) {}
};

// A shared string: the text sits inline after the header, or behind a pointer when the length field is negative.
struct Text_141009D00
{
    unsigned char pad00[0x10];
    int nLength;                            // 0x10
    unsigned char pad14[0x20 - 0x14];
    union
    {
        char aInline[8];                    // 0x20
        const char* pText;
    };

    const char* c_str() const { return nLength < 0 ? pText : aInline; }
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_141009D00(const Text_141009D00* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aInline;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_141009D00(const Text_141009D00* p)
{
    const char* pText = Data_141009D00(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
__forceinline bool IsEmpty_141009D00(const Text_141009D00* p) { return !HasText_141009D00(p); }
struct Name_141009D00
{
    Text_141009D00* pText;
};

struct Entry_141009D00
{
    unsigned long long nKey;                // 0x00
    int nId;                                // 0x08
    unsigned int nPad;                      // 0x0C
};
struct Map_141009D00
{
    Entry_141009D00* pEntries;              // 0x00
};
struct Table_141009D00
{
    unsigned char pad00[0x10];
    Map_141009D00 tMap;                     // 0x10

    Index_141009D00 sub_000000014100A240(const Name_141009D00* pName);   // 0x000000014100A240
};
extern Table_141009D00* g_0000000141D205D0;   // 0x0000000141D205D0
Index_141009D00* sub_000000014100A7A0(Map_141009D00* pMap, Index_141009D00* pResult, const Name_141009D00* pName);   // 0x000000014100A7A0

struct Lock_141009D00
{
    __forceinline Lock_141009D00() { EnterCriticalSection(&g_0000000141DCC980); }
    __forceinline ~Lock_141009D00() { LeaveCriticalSection(&g_0000000141DCC980); }
};

// 0x0000000141009D00
Index_141009D00 sub_0000000141009D00(const Name_141009D00* pName)
{
    Lock_141009D00 tLock;
    Table_141009D00* pTable = g_0000000141D205D0;
    if (!HasText_141009D00(pName->pText))
        return g_0000000141C48F60;
    Index_141009D00 tFound;
    sub_000000014100A7A0(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141C48F60)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return pTable->sub_000000014100A240(pName);
}
