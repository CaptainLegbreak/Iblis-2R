// Sets one stat value in the unit's sorted stat list: inserts it when new, removes it when it drops to zero (unless
// the stat keeps zero entries), marks the unit dirty for networked stats, and reports a real change to the stat
// callback. Before calling back, the inlined protection check verifies the callback lies inside the game module.
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

void sub_0000000140078480(unsigned char* pByte);   // 0x0000000140078480
void sub_0000000140078490(unsigned char* pByte);   // 0x0000000140078490

struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_140250C10
{
    Entry_140250C10* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};
Entry_140250C10* sub_0000000140250C10(Table_140250C10* table, int key);   // 0x0000000140250C10

struct Entry;
struct Array;
Entry* sub_0000000140250C90(Array* array, int key);   // 0x0000000140250C90

struct ModuleRange_0000000140251160
{
    unsigned long long nBase;               // 0x00
    unsigned long long nSize;               // 0x08
};
extern ModuleRange_0000000140251160* g_0000000141D68230;   // 0x0000000141D68230

struct Guard_0000000140251160
{
    char pad00[0x11];
    unsigned char nExpected;                // 0x11
};
extern Guard_0000000140251160* g_0000000141D68208;   // 0x0000000141D68208

extern const unsigned char g_0000000141717CC8[16];   // 0x0000000141717CC8
extern const unsigned char g_0000000141717CE8[16];   // 0x0000000141717CE8

typedef void (*StatCallback_0000000140251160)(void* pContext, void* pOwner, void* pSource, int nStat, int nOld,
                                              int nNew);

struct StatInfo_0000000140251160
{
    char pad00[0x05];
    unsigned char nFlags;                   // 0x05  bit 2: report changes
    char pad06[0x46];
    bool bKeepZero;                         // 0x4C
    char pad4D[0x02];
    bool bNetworked;                        // 0x4F
};

struct StatList_0000000140251160
{
    char pad000[0x1C];
    unsigned int nFlags;                    // 0x01C
    char pad020[0xC0];
    void* pOwner;                           // 0x0E0
    Table_140250C10 tStats;                 // 0x0E8
    char pad0F8[0xAB8];
    StatCallback_0000000140251160 pfnOnChange;  // 0xBB0
    void* pCallbackContext;                 // 0xBB8
};

static __forceinline unsigned char Scramble_0000000140251160(unsigned char n)
{
    return _rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3);
}

// 0x0000000140251160
void sub_0000000140251160(StatList_0000000140251160* pThis, int nStat, int nValue, StatInfo_0000000140251160* pInfo,
                          void* pSource)
{
    Table_140250C10* pStats = &pThis->tStats;
    Entry_140250C10* pEntry = sub_0000000140250C10(pStats, nStat);
    int* pValue;
    int nOld;
    if (!pEntry)
    {
        if (!nValue)
            return;
        pValue = &reinterpret_cast<Entry_140250C10*>(
            sub_0000000140250C90(reinterpret_cast<Array*>(pStats), nStat))->nValue;
        nOld = *pValue;
    }
    else
    {
        pValue = &pEntry->nValue;
        nOld = *pValue;
        if (!nValue && !pInfo->bKeepZero)
        {
            Entry_140250C10* pFirst = pStats->pEntries;
            Entry_140250C10* pWhere = pFirst + (pEntry - pFirst);
            Entry_140250C10* pEnd = pFirst + pStats->nCount;
            Entry_140250C10* pNext = pWhere + 1;
            unsigned long long nMove = pEnd - pNext;
            memmove(pWhere, pNext, nMove * sizeof(Entry_140250C10));
            --pStats->nCount;
            goto changed;
        }
    }
    *pValue = nValue;
    if (pInfo->bNetworked)
        pThis->nFlags |= 0x20000000;
changed:
    if (nOld == nValue || !pThis->pfnOnChange || !(pInfo->nFlags & 4))
        return;

    unsigned char nCheck;
    ModuleRange_0000000140251160* pRange = g_0000000141D68230;
    if (!pRange)
        nCheck = 0xEF;
    else
    {
        unsigned long long nCallback = (unsigned long long)pThis->pfnOnChange;
        unsigned char nInside = (nCallback < pRange->nBase + pRange->nSize && nCallback >= pRange->nBase) ? 0x69 : 0x68;
        unsigned long long nCode = (unsigned long long)Scramble_0000000140251160(nInside) ^ 0xCE;
        nCheck = (unsigned char)((g_0000000141717CC8[nCode >> 4] << 4) | g_0000000141717CC8[nCode & 0xF]);
    }
    sub_0000000140078480(&nCheck);
    nCheck = (unsigned char)((unsigned char)(nCheck + 4) - 4);
    sub_0000000140078490(&nCheck);
    unsigned char nDecoded = (unsigned char)((g_0000000141717CE8[nCheck >> 4] << 4) | g_0000000141717CE8[nCheck & 0xF]);
    if (Scramble_0000000140251160((unsigned char)(nDecoded ^ 0xCE)) == g_0000000141D68208->nExpected)
        *(volatile unsigned char*)0;
    pThis->pfnOnChange(pThis->pCallbackContext, pThis->pOwner, pSource, nStat, nOld, nValue);
}
