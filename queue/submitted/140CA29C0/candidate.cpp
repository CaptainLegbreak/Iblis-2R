#include "D2Assert.h"
#include <string.h>
struct Table_140761FF0;
struct ItemRecord_140CA29C0
{
    char pad000[0x80];
    int dwCode;                             // 0x080
    int dwNormalCode;                       // 0x084
    int dwUberCode;                         // 0x088
    int dwUltraCode;                        // 0x08C
    char pad090[0x6C];
    unsigned short wNameStr;                // 0x0FC
    char pad0FE[0xF];
    unsigned char n10D;                     // 0x10D
    char pad10E[0xB2];
};
struct D2DataTablesStrc
{
    char pad0000[0x220];
    const Table_140761FF0* pItemCodes;     // 0x0220
    char pad0228[0x1378];
    ItemRecord_140CA29C0* pItemsTxt;        // 0x15A0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const char g_00000001416AF8C8[];   // 0x00000001416AF8C8
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

struct StringView
{
    const char* pText;                      // 0x00
    unsigned long long nSize;               // 0x08

    void Set(const char* szText, unsigned long long nLength)
    {
        pText = szText;
        nSize = nLength;
    }
    void Set(const char* szText) { Set(szText, *szText ? strlen(szText) : 0); }
};
struct Kind_140CA29C0
{
    unsigned char nKind;                    // 0x00
};
struct Holder_140CA29C0
{
    char pad00[0x10];
    Kind_140CA29C0* pKind;                  // 0x10
};
struct Owner_140CA29C0
{
    char pad00[0x30];
    Holder_140CA29C0* pHolder;              // 0x30
};
struct Entry_140CA29C0
{
    const void* pVtbl;                      // 0x00
    unsigned char nType;                    // 0x08
    void* pContext;                         // 0x10
    StringView tName;                       // 0x18
    bool b28;                               // 0x28
    Owner_140CA29C0* pOwner;                // 0x30
    void* p38;                              // 0x38
    ItemRecord_140CA29C0* pItem;            // 0x40
    bool b48;                               // 0x48
    int nQuality;                           // 0x4C
    unsigned char n50;                      // 0x50
};

// non-original: an object with an empty destructor; it gives the order of the assert blocks at the end.
struct Scope_140CA29C0
{
    ~Scope_140CA29C0() {}
};
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
// The text behind a grammar tag like "[ms]" at its start.
inline const char* SkipTag(const char* szText)
{
    unsigned long long n = strlen(szText);
    while (n > 0 && szText[n] != ']')
        --n;
    if (szText[n] == ']' && n >= 3 && szText[n - 3] == '[')
        return szText + n + 1;
    return szText;
}
inline int GetQuality(const ItemRecord_140CA29C0* pItem)
{
    D2_ASSERT(pItem);
    int nQuality = 0;
    if (pItem)
    {
        const int dwCode = pItem->dwCode;
        if (dwCode == pItem->dwUberCode)
            nQuality = 1;
        else if (dwCode == pItem->dwUltraCode)
            nQuality = 2;
    }
    return nQuality;
}
inline int GetQuality2(const ItemRecord_140CA29C0* pItem) { return GetQuality(pItem); }
inline int GetQuality3(const ItemRecord_140CA29C0* pItem)
{
    int nQuality = 0;
    if (pItem)
    {
        const int dwCode = pItem->dwCode;
        if (dwCode == pItem->dwUberCode)
            nQuality = 1;
        else if (dwCode == pItem->dwUltraCode)
            nQuality = 2;
    }
    return nQuality;
}
inline ItemRecord_140CA29C0* GetItemByCode(unsigned char nVersion, int dwCode, int* pId)
{
    Scope_140CA29C0 tScope;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    const int nId = sub_0000000140761FF0(pTables->pItemCodes, dwCode);
    if (nId < 0)
    {
        *pId = 0;
        return nullptr;
    }
    *pId = nId;
    return &pTables->pItemsTxt[nId];
}
inline const char* GetString(unsigned short nKey) { return static_cast<const char*>(sub_0000000140477C70(nKey, g_00000001419018F8)); }
inline Kind_140CA29C0* GetKind(const Owner_140CA29C0* pOwner) { return pOwner->pHolder ? pOwner->pHolder->pKind : nullptr; }
inline unsigned char GetKindId(const Kind_140CA29C0* pKind) { return pKind->nKind; }


// Makes the entry of an item kind in a list.
// 0x0000000140CA29C0
Entry_140CA29C0* sub_0000000140CA29C0(Entry_140CA29C0* pThis, ItemRecord_140CA29C0* pItem, void* pContext, Owner_140CA29C0* pOwner)
{
    pThis->tName.Set(nullptr, 0);
    pThis->pOwner = nullptr;
    pThis->b28 = false;
    pThis->p38 = nullptr;
    pThis->pVtbl = g_00000001416AF8C8;
    pThis->pItem = nullptr;
    pThis->b48 = false;
    pThis->nQuality = 3;
    pThis->n50 = 0;
    pThis->pItem = pItem;
    pThis->pContext = pContext;
    pThis->nType = 2;
    pThis->tName.Set(SkipTag(GetString(pThis->pItem->wNameStr)));
    pThis->pOwner = pOwner;
    Kind_140CA29C0* pKind = GetKind(pOwner);
    if (pKind && (GetKindId(pKind) == 1 || GetKindId(pKind) == 14))
    {
        D2_ASSERT(pThis->pItem); pThis->nQuality = GetQuality3(pThis->pItem);
        int nId;
        ItemRecord_140CA29C0* pNormal = GetItemByCode(g_0000000141C78ABF, pThis->pItem->dwNormalCode, &nId);
        if (pNormal)
            pThis->n50 = pNormal->n10D;
    }
    return pThis;
}
