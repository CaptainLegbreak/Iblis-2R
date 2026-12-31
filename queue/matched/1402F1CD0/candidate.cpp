// iblis: std:c++17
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
// iblis: differs the same function under the type names this unit uses
bool sub_00000001402D13C0(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0
// iblis: differs the same function under the type names this unit uses
bool sub_00000001402D7E10(D2UnitStrc* pUnit, const ItemPosition* pFrom, const ItemPosition* pTo, const int* pItemIds, size_t nItems);   // 0x00000001402D7E10
// iblis: differs the same function under the type names this unit uses

inline bool TakeOut(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, size_t nItems)
{
    return sub_00000001402D8700(pUnit, nullptr, pPositions, nullptr, pItemIds, 0, nItems, false);
}
inline bool PutIn(D2UnitStrc* pUnit, const ItemPosition* pPositions, const int* pItemIds, size_t nItems)
{
    return sub_00000001402D13C0(pUnit, pPositions, pItemIds, nItems, false);
}

// Undoes a step at the end of the scope, unless it is dismissed.
template <class Undo>
class ScopeGuard
{
public:
    explicit ScopeGuard(const Undo& undo) : m_undo(undo), m_bDismissed(false) {}
    ~ScopeGuard()
    {
        if (!m_bDismissed)
            m_undo();
    }
    void Dismiss() { m_bDismissed = true; }
private:
    Undo m_undo;
    bool m_bDismissed;
};

// Trades one item for another between two units by way of the first unit's cursor; when a step fails the earlier ones are undone.
// 0x00000001402F1CD0
int sub_00000001402F1CD0(D2UnitStrc* pFirst, D2UnitStrc* pSecond, const int* pItemIds, const ItemPosition* pGiven, const ItemPosition* pTaken)
{
    const ItemPosition aHeld[2] = { ItemPosition(), pGiven[1] };
    const ItemPosition aPlaced[2] = { pTaken[0], ItemPosition() };
    if (!TakeOut(pSecond, &pGiven[0], &pItemIds[0], 1))
        return 1;
    ScopeGuard tPutBackGiven([&] { D2_ASSERT(PutIn(pSecond, &pGiven[0], &pItemIds[0], 1)); });
    if (!PutIn(pFirst, aHeld, &pItemIds[0], 1))
        return 2;
    ScopeGuard tTakeOutHeld([&] { D2_ASSERT(TakeOut(pFirst, aHeld, &pItemIds[0], 1)); });
    if (!sub_00000001402D7E10(pFirst, aHeld, aPlaced, pItemIds, 2))
        return 5;
    ScopeGuard tMoveBack([&] { D2_ASSERT(sub_00000001402D7E10(pFirst, aPlaced, aHeld, pItemIds, 2)); });
    if (!TakeOut(pFirst, aHeld, &pItemIds[1], 1))
        return 3;
    ScopeGuard tPutBackTaken([&] { D2_ASSERT(PutIn(pFirst, aHeld, &pItemIds[1], 1)); });
    if (!PutIn(pSecond, &pTaken[1], &pItemIds[1], 1))
        return 4;
    tPutBackTaken.Dismiss();
    tMoveBack.Dismiss();
    tTakeOutHeld.Dismiss();
    tPutBackGiven.Dismiss();
    return 0;
}
