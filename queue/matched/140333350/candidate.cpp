#include <string.h>
#include <intrin.h>
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* aSlots10[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};

// One entry of a player's list of the players it has dealt with.
struct Node_14037F410
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    int unk0x10;                            // 0x10
    int unk0x14;                            // 0x14
    Node_14037F410* pNext;                  // 0x18
};

struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_14037F410* pList;                  // 0x88
};

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x08 - 0x04];
    unsigned dwUnitId;                      // 0x008
    char unk0x00C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0xD8 - 0x90];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x1BD - 0xE0];
    uint8_t tableIndex;                     // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};

struct HeapInit_1407D0100;
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
HeapInit_1407D0100* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs the same parameters, under the types this unit uses
unsigned short sub_00000001403330E0(void* context, D2UnitStrc* player);   // 0x00000001403330E0
Node_14037F410* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
// iblis: differs the same parameters, under the types this unit uses

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->nFlags >= 0)
        return 0;
    return (pStats->aStates[nState >> 5] & (1 << (nState & 31))) != 0;
}

__forceinline unsigned int UNITS_GetId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwUnitId;
}

__forceinline uint16_t GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

__forceinline void Push(D2PlayerDataStrc* pData, Node_14037F410* pNode)
{
    if (pData)
    {
        pNode->pNext = pData->pList;
        pData->pList = pNode;
    }
}

__forceinline void Push(D2PlayerDataStrc& tData, Node_14037F410& tNode)
{
    tNode.pNext = tData.pList;
    tData.pList = &tNode;
}

// Puts the other player on a player's list, unless one of them is in one of two states or it is on the list already.
// 0x0000000140333350
void sub_0000000140333350(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    if (pPlayer == pOther)
        return;
    if (STATES_CheckState(pOther, 7) || STATES_CheckState(pPlayer, 7))
        return;
    if (STATES_CheckState(pOther, 186) || STATES_CheckState(pPlayer, 186))
        return;
    if (sub_00000001403331D0(pPlayer, pOther))
        return;
    sub_000000014075F1C0();
    Node_14037F410* pNode = static_cast<Node_14037F410*>(allocator.pVtbl->Alloc(&allocator, sizeof(Node_14037F410), 16));
    *pNode = Node_14037F410();
    pNode->nUnitId = UNITS_GetId(pOther);
    if (GetPartyId(pOther) != 0xFFFF)
        pNode->unk0x10 = 1;
    else
        pNode->unk0x10 = 0;

    Push(*pPlayerData, *pNode);

}
