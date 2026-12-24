// Adds an entry under the first free id at or after the one asked for, in an array sorted by id; its value is the
// array's old size.
#include "D2Assert.h"
#include <new>

typedef void* Entry_1401F8280;
struct Gap_1401F8280
{
    Entry_1401F8280* pFirst;                        // 0x00
    Entry_1401F8280* pAssign;                       // 0x08
    Entry_1401F8280* pLast;                         // 0x10
};
struct Vector_1401F8280
{
    Entry_1401F8280* pData;                         // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    Gap_1401F8280 InsertGap(Entry_1401F8280* pPosition);   // 0x00000001401F8280
};
struct IdSlot { unsigned int nId; unsigned int nValue; };
struct IdMap_140762060
{
    Vector_1401F8280 tSlots;                        // 0x00
    unsigned char aPad18[0x10];
    unsigned long long n28;                         // 0x28
};
inline IdSlot* LowerBound(IdSlot* pFirst, IdSlot* pLast, unsigned int nId)
{
    while (pFirst != pLast)
    {
        IdSlot* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nId < nId)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}
struct IdSlots : Vector_1401F8280
{
    IdSlot* begin() { return reinterpret_cast<IdSlot*>(pData); }
    IdSlot* end() { return begin() + nSize; }
    void emplace(IdSlot* pSlot, unsigned int nId, unsigned int nValue)
    {
        IdSlot tNew{ nId, nValue };
        Gap_1401F8280 tGap = InsertGap(reinterpret_cast<Entry_1401F8280*>(pSlot));
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) IdSlot(tNew);
        else
            *reinterpret_cast<IdSlot*>(tGap.pFirst) = tNew;
    }
};

// 0x0000000140762060
unsigned int sub_0000000140762060_AddId(IdMap_140762060* pMap, unsigned int nId)
{
    D2_ASSERT(pMap);
    D2_ASSERT(pMap->n28 == 0);
    IdSlots& tSlots = reinterpret_cast<IdSlots&>(pMap->tSlots);
    IdSlot* pSlot = LowerBound(tSlots.begin(), tSlots.end(), nId);
    IdSlot t{ nId, (unsigned int)tSlots.nSize };
    while (pSlot != tSlots.end() && pSlot->nId == t.nId)
    {
        t = IdSlot{ t.nId + 1, (unsigned int)tSlots.nSize };
        ++pSlot;
    }
    const long long nIndex = pSlot - tSlots.begin();
    tSlots.emplace(pSlot, t.nId, t.nValue);
    return tSlots.begin()[nIndex].nValue;
}
