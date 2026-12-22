// Adds an entry under the first free id at or after the one asked for, in an array sorted by id; its value is the
// array's old size.
#include "D2Assert.h"
#include <new>

typedef void* Entry_14023D3A0;
struct Gap_14023D3A0
{
    Entry_14023D3A0* pFirst;                        // 0x00
    Entry_14023D3A0* pAssign;                       // 0x08
    Entry_14023D3A0* pLast;                         // 0x10
};
struct Vector_14023D3A0
{
    Entry_14023D3A0* pData;                         // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    Gap_14023D3A0 InsertGap(Entry_14023D3A0* pPosition);   // 0x000000014023D3A0
};
struct IdSlot { unsigned int nId; unsigned int nValue; };
struct IdMap_1407D2FA0
{
    Vector_14023D3A0 tSlots;                        // 0x00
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
struct IdSlots : Vector_14023D3A0
{
    IdSlot* begin() { return reinterpret_cast<IdSlot*>(pData); }
    IdSlot* end() { return begin() + nSize; }
    void emplace(IdSlot* pSlot, unsigned int nId, unsigned int nValue)
    {
        IdSlot tNew{ nId, nValue };
        Gap_14023D3A0 tGap = InsertGap(reinterpret_cast<Entry_14023D3A0*>(pSlot));
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) IdSlot(tNew);
        else
            *reinterpret_cast<IdSlot*>(tGap.pFirst) = tNew;
    }
};

// 0x00000001407D2FA0
unsigned int sub_00000001407D2FA0_AddId(IdMap_1407D2FA0* pMap, unsigned int nId)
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
