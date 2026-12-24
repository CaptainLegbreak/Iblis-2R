#include "D2Assert.h"

struct Node_140333260
{
    unsigned int nUnitId;                   // 0x00
    char unk0x04[0x18 - 0x04];
    Node_140333260* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_140333260* pList;                  // 0x88
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    unsigned int id;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

struct MemoryPool_140333260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // +0x20
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
void sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs this unit's own view of the types; same registers and sizes

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->id;
}

// Removes the other unit's node from the player's list and frees it; a player has no node for itself.
// 0x0000000140333260
void sub_0000000140333260(void* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    Node_140333260* pPrevious = nullptr;
    const unsigned int nUnitId = UNITS_GetUnitId(pOther);
    if (pPlayer == pOther)
        return;
    Node_140333260* pNode = pPlayerData->pList;
    if (pNode)
    {
        do
        {
            Node_140333260* pNext = pNode->pNext;
            if (pNode->nUnitId == nUnitId)
            {
                if (pPrevious)
                    pPrevious->pNext = pNext;
                else
                    pPlayerData->pList = pNext;
                sub_000000014075F1C0();
                MemoryPool_140333260* pPool = (MemoryPool_140333260*)((char*)&allocator);
                pPool->Free(pNode);
                return;
            }
            pPrevious = pNode;
            pNode = pNext;
        } while (pNode);
    }
}
