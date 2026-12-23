#include "D2Assert.h"

struct Node_14037EAE0
{
    unsigned int nUnitId;                   // 0x00
    char unk0x04[0x18 - 0x04];
    Node_14037EAE0* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_14037EAE0* pList;                  // 0x88
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    unsigned int id;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

struct MemoryPool_14037EAE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // +0x20
};
extern char allocator[];   // 0x0000000141D0B100
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs this unit's own view of the types; same registers and sizes

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->id;
}

// Removes the other unit's node from the player's list and frees it; a player has no node for itself.
// 0x000000014037EAE0
void sub_000000014037EAE0(void* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    Node_14037EAE0* pPrevious = nullptr;
    const unsigned int nUnitId = UNITS_GetUnitId(pOther);
    if (pPlayer == pOther)
        return;
    Node_14037EAE0* pNode = pPlayerData->pList;
    if (pNode)
    {
        do
        {
            Node_14037EAE0* pNext = pNode->pNext;
            if (pNode->nUnitId == nUnitId)
            {
                if (pPrevious)
                    pPrevious->pNext = pNext;
                else
                    pPlayerData->pList = pNext;
                sub_00000001407D0100();
                MemoryPool_14037EAE0* pPool = (MemoryPool_14037EAE0*)allocator;
                pPool->Free(pNode);
                return;
            }
            pPrevious = pNode;
            pNode = pNext;
        } while (pNode);
    }
}
