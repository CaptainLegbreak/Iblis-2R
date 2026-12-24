#include "D2Assert.h"

struct Entry_1400C78A0
{
    unsigned int nKey;                      // 0x00
    int nId;                                // 0x04
    char pad08[0x10 - 0x8];
};

struct Table_1400C78A0
{
    char pad00[0x28];
    Entry_1400C78A0* pEntries;              // 0x28   sorted by key
    unsigned long long nEntries;            // 0x30
};

struct Object_1400C5E40
{
    char pad00[0x78];
    Table_1400C78A0* pTable;                // 0x78
};

int sub_00000001400C5E40(Object_1400C5E40* pObject);   // 0x00000001400C5E40

// The unit's entry with this key (the unit's current one when -1) and id, or null.
// 0x00000001400C78A0
Entry_1400C78A0* sub_00000001400C78A0(Object_1400C5E40* pUnit, int nId, unsigned int nKey)
{
    D2_ASSERT(pUnit && pUnit->pTable);
    Table_1400C78A0* pTable = pUnit->pTable;
    if (nKey == (unsigned int)-1)
        nKey = sub_00000001400C5E40(pUnit);
    Entry_1400C78A0* pFirst = pTable->pEntries;
    Entry_1400C78A0* const pBegin = pFirst;
    Entry_1400C78A0* pLast = pFirst + pTable->nEntries;
    while (pFirst != pLast)
    {
        Entry_1400C78A0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    for (; pFirst != pBegin + pTable->nEntries && pFirst->nKey == nKey; ++pFirst)
    {
        if (pFirst->nId == nId)
            return pFirst;
    }
    return nullptr;
}
