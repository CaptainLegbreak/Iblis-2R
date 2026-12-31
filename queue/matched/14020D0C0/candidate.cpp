#include <cstring>
// STATLIST_... : adds a value to a stat of the list's extended owner and of every list above it, telling each one's owner.
struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08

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

struct StatRecord
{
    char aUnknown00[4];
    unsigned char n04;                      // 0x04
    unsigned char nFlags;                      // 0x05
    char aUnknown06[0x4C - 6];
    bool b4C;                               // 0x4C
    bool b4D;                               // 0x4D
    bool b4E;                               // 0x4E
    bool b4F;                               // 0x4F
};
typedef void (*StatCallback_14020BBF0)(void* pContext, void* pOwner, void* pUnit, int nStat, int nOld, int nNew);
struct StatList
{
    char aUnknown000[8];
    int dwOwnerType;                        // 0x08
    char aUnknown00C[0x10];
    unsigned int flags;                   // 0x1C
    char aUnknown020[0x78 - 0x20];
    StatList* pParent;                      // 0x78
    char aUnknown080[0xA0 - 0x80];
    void* pOwner;                           // 0xA0
    Table_14020B870 tStats;                 // 0xA8
    char aUnknown0B8[0xB70 - 0xB8];
    StatCallback_14020BBF0 pfnCallback;     // 0xB70
    void* pContext;                         // 0xB78
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
void sub_000000014020BCF0(StatList* pStatList, int nLayer_StatId, int nValue, void* pUnit);   // 0x000000014020BCF0
void sub_000000014020CD70(StatList* pStatList, int nLayer_StatId, StatRecord* pRecord, void* pUnit);   // 0x000000014020CD70

inline StatList* STATLIST_GetExtended(StatList* pList)
{
    if (pList->flags & 0x80000000)
        return pList;
    return pList->pParent;
}
inline void AddStat_14020D0C0(StatList* pList, int nKey, int nValue, StatRecord* pRecord, void* pUnit)
{
    Entry_14020B870* pEntry = sub_000000014020B870(&pList->tStats, nKey);
    if (!pEntry)
        pEntry = sub_000000014020B8F0(&pList->tStats, nKey);
    const int nOld = pEntry->nValue;
    const int nNew = pEntry->nValue += nValue;
    if (pEntry->nValue > 0 && pRecord->b4F)
        pList->flags |= 0x20000000;
    if (pEntry->nValue == 0 && !pRecord->b4C)
        pList->tStats.Erase(pEntry);
    if (pList->pfnCallback && (pRecord->nFlags & 4))
        pList->pfnCallback(pList->pContext, pList->pOwner, pUnit, nKey, nOld, nNew);
}

// 0x000000014020D0C0
void sub_000000014020D0C0(unsigned char nVersion, StatList* pStatList, int nLayer_StatId, int nValue, void* pUnit)
{
    if (!nValue)
        return;
    const int nStat = (unsigned short)(nLayer_StatId >> 16);
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return;
    if (pStatList->flags & 0x2000)
        return;
    StatList* pParent = STATLIST_GetExtended(pStatList);
    if (!pParent)
        return;
    const int bDamage = pRecord->n04 & 4;
    while (pParent)
    {

        if (pStatList->dwOwnerType == 0 && ((nStat >= 57 && nStat <= 59) || nStat == 326))
            sub_000000014020BCF0(pParent, nLayer_StatId, nValue, pUnit);
        if (pRecord->b4D || pRecord->b4E)
            sub_000000014020CD70(pParent, nLayer_StatId, pRecord, pUnit);
        else
            AddStat_14020D0C0(pParent, nLayer_StatId, nValue, pRecord, pUnit);
        pStatList = pParent;
        pParent = pParent->pParent;
        if (pStatList->flags & 0x2000)
            break;
        if (bDamage && (pStatList->flags & 0x40000000))
            break;
    }

}
