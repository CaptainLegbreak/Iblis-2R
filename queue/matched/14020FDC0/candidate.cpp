#include "D2Assert.h"
#include <cstring>

struct D2ItemStatCostTxt
{
    char unk0x00[0x4D];
    bool bOp4D;                             // 0x4D
    bool bOp4E;                             // 0x4E
    bool bOp4F;                             // 0x4F
    char unk0x50[4];
    unsigned short aLinked[3];              // 0x54
    char unk0x5A[0x144 - 0x5A];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1258];
    D2ItemStatCostTxt* pItemStatCostTxt;    // 0x1258
    unsigned long long nItemStatCostTxtRecordCount;   // 0x1260
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2UnitStrc
{
    char unk0x000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08

    Entry_14020B870* begin() { return pEntries; }
    Entry_14020B870* end() { return pEntries + nCount; }
    __forceinline void Erase(Entry_14020B870* pEntry)
    {
        Entry_14020B870* pBegin = pEntries;
        Entry_14020B870* pWhere = pBegin + (pEntry - pBegin);
        Entry_14020B870* pNext = pWhere + 1;
        Entry_14020B870* pEnd = pBegin + nCount;
        memcpy(pWhere, pNext, (pEnd - pNext) * sizeof(Entry_14020B870));
        --nCount;
    }
};
Entry_14020B870* sub_000000014020B870(Table_14020B870* table, int key);   // 0x000000014020B870
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array, int key);   // 0x000000014020B8F0

struct D2StatListStrc_14020FDC0
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x020[0x30 - 0x20];
    Table_14020B870 tBaseStats;             // 0x30
    char unk0x040[0x78 - 0x40];
    D2StatListStrc_14020FDC0* pParent;      // 0x78
    char unk0x080[0xA8 - 0x80];
    Table_14020B870 tFullStats;             // 0xA8
};

int sub_000000014020BFF0(void* pTarget, int nKey);   // 0x000000014020BFF0
struct D2ItemStatCostStrc_14020BBF0
{
    char aUnknown00[5];
    unsigned char n05;                      // 0x05
    char aUnknown06[0x4C - 6];
    bool b4C;                               // 0x4C
    char aUnknown4D[2];
    bool b4F;                               // 0x4F
};
typedef void (*StatCallback_14020BBF0)(void* pContext, void* pOwner, void* pUnit, int nStat, int nOld, int nNew);
struct D2StatListExStrc_14020BBF0
{
    char aUnknown000[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char aUnknown020[0xA0 - 0x20];
    void* pOwner;                           // 0xA0
    Table_14020B870 tStats;                 // 0xA8
    char aUnknown0B8[0xB70 - 0xB8];
    StatCallback_14020BBF0 pfnCallback;     // 0xB70
    void* pContext;                         // 0xB78
};

// The callee, verified in its own unit: the compiler knew that it only reads the list it gets, so the caller's own list needs no home.
// 0x000000014020BBF0
static __declspec(noinline) void sub_000000014020BBF0(D2StatListExStrc_14020BBF0* pList, int nStat, int nValue, D2ItemStatCostStrc_14020BBF0* pRecord, void* pUnit)
{
    Entry_14020B870* pEntry = sub_000000014020B870(&pList->tStats, nStat);
    if (!pEntry)
    {
        if (!nValue)
            return;
        pEntry = sub_000000014020B8F0(&pList->tStats, nStat);
    }
    int nOld = pEntry->nValue;
    if (!nValue && !pRecord->b4C)
    {
        pList->tStats.Erase(pEntry);
    }
    else
    {
        pEntry->nValue = nValue;
        if (pRecord->b4F)
            pList->dwFlags |= 0x20000000;
    }
    if (nOld != nValue && pList->pfnCallback && (pRecord->n05 & 4))
        pList->pfnCallback(pList->pContext, pList->pOwner, pUnit, nStat, nOld, nValue);
}


__forceinline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}
__forceinline D2ItemStatCostTxt* DATATBLS_GetItemStatCostTxtRecord(unsigned char nVersion, int nKey)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    const unsigned int nId = (unsigned short)(nKey >> 16);
    if (nId < pTables->nItemStatCostTxtRecordCount)
        return &pTables->pItemStatCostTxt[nId];
    return nullptr;
}
__forceinline bool STATLIST_HasStat(Table_14020B870& tStats, int nKey)
{
    for (Entry_14020B870& tEntry : tStats)
    {
        if (tEntry.nKey == nKey)
            return true;
    }
    return false;
}

// Works out again the stats that depend on those in a list: each one that does is set on the full list if it isn't there yet.
// 0x000000014020FDC0
void sub_000000014020FDC0(D2UnitStrc* pUnit, D2StatListStrc_14020FDC0* pList)
{
    D2StatListStrc_14020FDC0* pListEx = pList->dwFlags < 0 ? pList : pList->pParent;
    int aKeys[16];
    Table_14020B870& tStats = pList->dwFlags < 0 ? pList->tFullStats : pList->tBaseStats;
    int nKeys = 0;
    const unsigned char nVersion = UNITS_GetDataSet(pUnit);
    for (Entry_14020B870& tEntry : tStats)
    {
        const int nKey = tEntry.nKey;
        D2ItemStatCostTxt* pRecord = DATATBLS_GetItemStatCostTxtRecord(nVersion, nKey);
        if (pRecord && pRecord->bOp4F)
            aKeys[nKeys++] = nKey;
    }
    for (int i = 0; i < nKeys; ++i)
    {
        const int nKey = aKeys[i];
        D2ItemStatCostTxt* pRecord = DATATBLS_GetItemStatCostTxtRecord(nVersion, nKey);
        if (pRecord && (pRecord->bOp4D || pRecord->bOp4E))
        {
            const int nValue = sub_000000014020BFF0(pListEx, nKey);
            for (int j = 0; j < 3; ++j)
            {
                if (pRecord->aLinked[j] == 0xFFFF)
                    break;
                if (!STATLIST_HasStat(pListEx->tFullStats, nKey))
                    sub_000000014020BBF0(reinterpret_cast<D2StatListExStrc_14020BBF0*>(pListEx), nKey, nValue, reinterpret_cast<D2ItemStatCostStrc_14020BBF0*>(pRecord), nullptr);
            }
        }
    }
}
