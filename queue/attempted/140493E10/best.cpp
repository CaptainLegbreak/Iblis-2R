#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_14006CB50
{
    char unk0x000[0x10B];
    uint8_t nMode;                          // 0x10B
    unsigned short nIndex;                  // 0x10C
    char unk0x10E[0x128 - 0x10E];
};
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

// Non-original data-table count prefix view reads the observed 11F0 field without redefining the shared table type.
inline int Count_140493E10(const D2DataTablesStrc* pTable) { return *(const int*)((const char*)pTable + 0x11F0); }

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Entry_140493E10
{
    short* pRecord;                         // 0x00
    Entry_140493E10* pNext;                 // 0x08
    char unk0x10[0x38 - 0x10];
    int nOrder;                             // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nSlot;                              // 0x44
    char unk0x48[0x4C - 0x48];
    int nDisabled;                          // 0x4C
};

struct List_140493E10
{
    Entry_140493E10* pHead;                 // 0x00
    char unk0x08[0x18 - 0x08];
    Entry_140493E10* pSelected;             // 0x18
};

struct Target_140493E10
{
    char unk0x000[0x4];
    int nClassId;                           // 0x004
    char unk0x008[0x100 - 0x8];
    List_140493E10* pList;                  // 0x100
    char unk0x108[0x12C - 0x108];
    int nStamp;                             // 0x12C
};

inline int GetClassId_140493E10(Target_140493E10* pUnit)
{
    return pUnit ? pUnit->nClassId : -1;
}

struct Source_140493E10
{
    char unk0x000[0x106];
    uint8_t nVersion;                       // 0x106
    char unk0x107[0x16C - 0x107];
    int nStamp;                             // 0x16C
};

// Looks up the target's linked record; when it names an index, selects the target's best matching entry for it and
// stamps both with the source's next counter. Returns the record's mode below 16, otherwise 1.
// 0x0000000140493E10
int sub_0000000140493E10(Source_140493E10* pSource, Target_140493E10* pTarget)
{
    Linked_14006CB50* pLinked = sub_000000014006CB50(pSource->nVersion, GetClassId_140493E10(pTarget));
    if (!pLinked)
        return 1;

    unsigned short nIndex = pLinked->nIndex;
    if (nIndex && nIndex < Count_140493E10(DATATBLS_GetDataTables(pSource->nVersion)))
    {
        D2_ASSERT(pTarget);
        Entry_140493E10* pBest = nullptr;
        if (pTarget->pList)
        {
            for (Entry_140493E10* pEntry = pTarget->pList->pHead; pEntry; pEntry = pEntry->pNext)
            {
                if (*pEntry->pRecord != nIndex || pEntry->nDisabled)
                    continue;
                if (!pBest)
                    pBest = pEntry;
                else if (pEntry->nSlot == -1)
                    pBest = pEntry;
                else if (pBest->nSlot != -1 && pEntry->nOrder > pBest->nOrder)
                    pBest = pEntry;
            }
        }
        int nStamp = pSource->nStamp == 0x7FFFFFFE ? 1 : pSource->nStamp + 1;
        pSource->nStamp = nStamp;
        if (pTarget->pList)
            pTarget->pList->pSelected = pBest;
        pTarget->nStamp = nStamp;
    }

    if (pLinked->nMode < 0x10)
        return pLinked->nMode;
    return 1;
}
