#include "D2Assert.h"

struct Entry_1400DF040
{
    unsigned int nKey;                      // 0x00
    int nId;                                // 0x04
    char pad08[0x10 - 0x8];
};

struct Table_1400DF040
{
    char pad00[0x28];
    Entry_1400DF040* pEntries;              // 0x28   sorted by key
    unsigned long long nEntries;            // 0x30
};

struct Unit_1400DF040
{
    char pad00[0x78];
    Table_1400DF040* pTable;                // 0x78
};

unsigned int sub_00000001400DD640(Unit_1400DF040* pUnit);   // 0x00000001400DD640

// The unit's entry with this key (the unit's current one when -1) and id, or null.
// 0x00000001400DF040
Entry_1400DF040* sub_00000001400DF040(Unit_1400DF040* pUnit, int nId, unsigned int nKey)
{
    D2_ASSERT(pUnit && pUnit->pTable);
    Table_1400DF040* pTable = pUnit->pTable;
    if (nKey == (unsigned int)-1)
        nKey = sub_00000001400DD640(pUnit);
    Entry_1400DF040* pBegin = pTable->pEntries;
    unsigned long long nEntries = pTable->nEntries;
    Entry_1400DF040* pFirst = pBegin;
    Entry_1400DF040* pLast = pBegin + nEntries;
    while (pFirst != pLast)
    {
        Entry_1400DF040* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    for (Entry_1400DF040* pEnd = pBegin + *(volatile unsigned long long*)&pTable->nEntries; pFirst != pEnd && pFirst->nKey == nKey; ++pFirst)
    {
        if (pFirst->nId == nId)
            return pFirst;
    }
    return nullptr;
}
