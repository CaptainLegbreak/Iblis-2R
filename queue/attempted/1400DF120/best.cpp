#include "D2Assert.h"
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Entry_1400DF040
{
    unsigned int nKey;                      // 0x00
    int nId;                                // 0x04
    void* pData;                            // 0x08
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

// Takes the entry holding pData out of the unit's table.
inline void RemoveEntry(Table_1400DF040* pTable, void* pData)
{
    D2_ASSERT(pTable);
    Entry_1400DF040* pEntry = pTable->pEntries;
    unsigned long long nEntries = pTable->nEntries;
    Entry_1400DF040* pEnd = pEntry + nEntries;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->pData == pData)
            break;
    }
    D2_ASSERT(pEntry != pEnd);
    Entry_1400DF040* pNext = pEntry + 1;
    memcpy(pEntry, pNext, (char*)&pTable->pEntries[nEntries] - (char*)pNext);
    --pTable->nEntries;
}

// Finds the unit's entry with this key (the unit's current one when -1): 0 with it in *ppEntry when it has this id;
// 1 when there is none; when the key's entry has another id, it is dropped from the table, *ppEntry is null and 1.
// 0x00000001400DF120
int sub_00000001400DF120(Unit_1400DF040* pUnit, int nId, Entry_1400DF040** ppEntry, unsigned int nKey)
{
    D2_ASSERT(pUnit && pUnit->pTable);
    Table_1400DF040* pTable = pUnit->pTable;
    if (nKey == (unsigned int)-1)
        nKey = sub_00000001400DD640(pUnit);
    Entry_1400DF040* pFirst = pTable->pEntries;
    Entry_1400DF040* const pBegin = pFirst;
    Entry_1400DF040* pLast = pFirst + pTable->nEntries;
    while (pFirst != pLast)
    {
        Entry_1400DF040* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst == pBegin + pTable->nEntries || pFirst->nKey != nKey)
        return 1;
    if (pFirst->nId == nId)
    {
        *ppEntry = pFirst;
        return 0;
    }
    Table_1400DF040* pOwn = pUnit->pTable;
    void* pData = pFirst->pData;
    *ppEntry = nullptr;
    RemoveEntry(pOwn, pData);
    return 1;
}
