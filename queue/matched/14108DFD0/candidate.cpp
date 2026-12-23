// Looks a name up in the global name table under its lock: an empty name gives "none"; a known name gives its
// stored id; a new one is added by 0x14108E510.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141EBBD50;   // 0x0000000141EBBD50
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Index_14108DFD0
{
    int nValue;

    Index_14108DFD0() {}
    Index_14108DFD0(int nIndex) : nValue(nIndex) {}
};

// A shared string: the text sits inline after the header, or behind a pointer when the length field is negative.
struct Text_14108DFD0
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
__forceinline const char* Data_14108DFD0(const Text_14108DFD0* p)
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
__forceinline bool HasText_14108DFD0(const Text_14108DFD0* p)
{
    const char* pText = Data_14108DFD0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
__forceinline bool IsEmpty_14108DFD0(const Text_14108DFD0* p) { return !HasText_14108DFD0(p); }
struct Name_14108DFD0
{
    Text_14108DFD0* pText;
};

struct Entry_14108DFD0
{
    unsigned long long nKey;                // 0x00
    int nId;                                // 0x08
    unsigned int nPad;                      // 0x0C
};
struct Map_14108DFD0
{
    Entry_14108DFD0* pEntries;              // 0x00
};
struct Table_14108DFD0
{
    unsigned char pad00[0x10];
    Map_14108DFD0 tMap;                     // 0x10

    Index_14108DFD0 sub_000000014108E510(const Name_14108DFD0* pName);   // 0x000000014108E510
};
extern Table_14108DFD0* g_0000000141E0F800;   // 0x0000000141E0F800
Index_14108DFD0* sub_000000014108EA70(Map_14108DFD0* pMap, Index_14108DFD0* pResult, const Name_14108DFD0* pName);   // 0x000000014108EA70

struct Lock_14108DFD0
{
    __forceinline Lock_14108DFD0() { EnterCriticalSection(&g_0000000141EBBD50); }
    __forceinline ~Lock_14108DFD0() { LeaveCriticalSection(&g_0000000141EBBD50); }
};

// 0x000000014108DFD0
Index_14108DFD0 sub_000000014108DFD0(const Name_14108DFD0* pName)
{
    Lock_14108DFD0 tLock;
    Table_14108DFD0* pTable = g_0000000141E0F800;
    if (!HasText_14108DFD0(pName->pText))
        return g_0000000141D38140;
    Index_14108DFD0 tFound;
    sub_000000014108EA70(&pTable->tMap, &tFound, pName);
    if (tFound.nValue != g_0000000141D38140)
        return pTable->tMap.pEntries[(unsigned int)tFound.nValue].nId;
    return pTable->sub_000000014108E510(pName);
}
