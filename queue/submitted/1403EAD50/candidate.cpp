#include "D2Assert.h"

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);   // 0x20
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;      // 0x00
};

struct Unit
{
    int type;                               // 0x000
    char pad[0x12C];
    int state;                              // 0x130
};

struct Node_1403EAD50
{
    Unit* unit;                             // 0x00
    int field8;                             // 0x08
    int fieldC;                             // 0x0C
    Node_1403EAD50* next;                             // 0x10
    Node_1403EAD50* prev;                             // 0x18
};

struct Game
{
    char pad[0x21E0];
    Node_1403EAD50* heads[10];                        // 0x21E0
};

HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// The helpers defined inline have no call here: the link inlined them.
inline IAllocator_415AEB00* GetAllocator()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline void FreeNode(Node_1403EAD50* pNode)
{
    IAllocator_415AEB00* pAllocator = GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, pNode);
}

inline int UnitGetType(Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline int UnitGetTargetListNo(Unit* pUnit)
{
    if (!pUnit)
        return 11;
    return pUnit->state;
}

inline void UnitSetTargetListNo(Unit* pUnit, int nList)
{
    if (!pUnit)
        return;
    pUnit->state = nList;
}

// Takes a unit off the target list it is on and frees its entry there. Lists 0 to 7 start with a head entry that stays.
// 0x00000001403EAD50
void sub_00000001403EAD50(Game* pGame, Unit* pUnit)
{
    if (!pGame || !pUnit)
        return;
    if (UnitGetType(pUnit) != 0 && UnitGetType(pUnit) != 1)
        return;
    const int nList = UnitGetTargetListNo(pUnit);
    if (nList == 11)
        return;
    Node_1403EAD50* pTarget = pGame->heads[nList];
    if (!pTarget)
        return;
    if (nList < 8)
    {
        for (pTarget = pTarget->next; pTarget; pTarget = pTarget->next)
        {
            if (pTarget->unit == pUnit)
            {
                pTarget->prev->next = pTarget->next;
                if (pTarget->next)
                    pTarget->next->prev = pTarget->prev;
                break;
            }
        }
    }
    else
    {
        Node_1403EAD50* pFirst = pTarget;
        for (; pTarget; pTarget = pTarget->next)
        {
            if (pTarget->unit == pUnit)
            {
                if (pTarget == pFirst)
                {
                    pGame->heads[nList] = pTarget->next;
                    if (pTarget->next)
                        pTarget->next->prev = nullptr;
                }
                else
                {
                    pTarget->prev->next = pTarget->next;
                    if (pTarget->next)
                        pTarget->next->prev = pTarget->prev;
                }
                break;
            }
        }
    }
    if (pTarget)
        FreeNode(pTarget);
    UnitSetTargetListNo(pUnit, 11);
}
