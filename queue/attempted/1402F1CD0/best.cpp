#include "D2Assert.h"

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor (0x140243430).
    ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
struct D2UnitStrc;

bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, const ItemPosition* pPositions, void* pArg4, const int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
bool sub_00000001402D13C0(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0
__declspec(noalias) bool sub_00000001402D7E10(D2UnitStrc* pUnit, const ItemPosition* pFrom, const ItemPosition* pTo, const int* pItemIds, size_t nItems);   // 0x00000001402D7E10

inline bool TakeOut(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems)
{
    return sub_00000001402D8700(pUnit, nullptr, pPositions, nullptr, pItemIds, 0, nItems, false);
}

inline bool PutIn(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems)
{
    return sub_00000001402D13C0(pUnit, pPositions, pItemIds, nItems, false);
}

// Trades one item for another between two units by way of the first unit's cursor; when a step fails the earlier ones are undone.
// 0x00000001402F1CD0
int sub_00000001402F1CD0(D2UnitStrc* pFirst, D2UnitStrc* pSecond, const int* pItemIds, const ItemPosition* pGiven, const ItemPosition* pTaken)
{
    ItemPosition aHeld[2];
    aHeld[1] = pGiven[1];
    ItemPosition aPlaced[2];
    aPlaced[0] = pTaken[0];
    aPlaced[1].nMode = 4;
    aPlaced[1].nPage = 0xFF;
    aPlaced[1].tPoint.X = 0;
    aPlaced[1].tPoint.Y = 0;
    aPlaced[1].nBodyLoc = 0;
    if (!TakeOut(pSecond, pGiven, pItemIds, 1))
        return 1;

    int nResult;
    if (!PutIn(pFirst, aHeld, pItemIds, 1))
    {
        nResult = 2;
        goto Undo1;
    }
    if (!sub_00000001402D7E10(pFirst, aHeld, aPlaced, pItemIds, 2))
    {
        nResult = 5;
        goto Undo2;
    }
    if (!TakeOut(pFirst, aHeld, pItemIds + 1, 1))
    {
        nResult = 3;
        goto Undo3;
    }
    if (!PutIn(pSecond, pTaken + 1, pItemIds + 1, 1))
    {
        nResult = 4;
        goto Undo4;
    }
    nResult = 0;
    goto Done;

Undo4:
    D2_ASSERT(PutIn(pFirst, aHeld, pItemIds + 1, 1));
Undo3:
    D2_ASSERT(sub_00000001402D7E10(pFirst, aPlaced, aHeld, pItemIds, 2));
Undo2:
    D2_ASSERT(TakeOut(pFirst, aHeld, pItemIds, 1));
Undo1:
    D2_ASSERT(PutIn(pSecond, pGiven, pItemIds, 1));
Done:
    return nResult;
}
