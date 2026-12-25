#include <cstring>
// Sets a stat in the list's sorted array, or erases it when the value is 0 and the stat's record allows that, then tells the list's owner.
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

// 0x000000014020BBF0
void sub_000000014020BBF0(D2StatListExStrc_14020BBF0* pList, int nStat, int nValue, D2ItemStatCostStrc_14020BBF0* pRecord, void* pUnit)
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
