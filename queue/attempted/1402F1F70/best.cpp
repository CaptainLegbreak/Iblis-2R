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
bool sub_00000001402D7E10(D2UnitStrc* pUnit, const ItemPosition* pFrom, const ItemPosition* pTo, const int* pItemIds, size_t nItems);   // 0x00000001402D7E10

inline bool TakeOut(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems)
{
    return sub_00000001402D8700(pUnit, nullptr, pPositions, nullptr, pItemIds, 0, nItems, false);
}

inline bool PutIn(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems)
{
    return sub_00000001402D13C0(pUnit, pPositions, pItemIds, nItems, false);
}

// Trades one item for two between two units, step by step; when a step fails the earlier ones are undone.
// 0x00000001402F1F70
int sub_00000001402F1F70(D2UnitStrc* pFirst, D2UnitStrc* pSecond, const int* pItemIds, const ItemPosition* pGiven, const ItemPosition* pTaken, const ItemPosition* pHeld)
{
    int nResult = 0;
    if (!TakeOut(pSecond, pGiven, pItemIds, 1))
        return 1;
    if (!TakeOut(pFirst, pGiven + 1, pItemIds + 1, 2))
    {
        nResult = 3;
    }
    else
    {
        if (!PutIn(pFirst, pHeld, pItemIds, 1))
        {
            nResult = 2;
        }
        else
        {
            if (!PutIn(pSecond, pTaken + 1, pItemIds + 1, 2))
            {
                nResult = 4;
            }
            else
            {
                if (!sub_00000001402D7E10(pFirst, pHeld, pTaken, pItemIds, 1))
                    nResult = 5;
                if (nResult)
                    D2_ASSERT(TakeOut(pSecond, pTaken + 1, pItemIds + 1, 2));
            }
            if (nResult)
                D2_ASSERT(TakeOut(pFirst, pHeld, pItemIds, 1));
        }
        if (nResult)
            D2_ASSERT(PutIn(pFirst, pGiven + 1, pItemIds + 1, 2));
    }
    if (nResult)
        D2_ASSERT(PutIn(pSecond, pGiven, pItemIds, 1));
    return nResult;
}
