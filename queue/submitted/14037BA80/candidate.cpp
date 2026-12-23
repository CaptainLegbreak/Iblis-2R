// SUNITINACTIVE_FreeInactiveUnitLists: frees every sleeping unit, item and monster list of every act.
// After Iblis-Codex's SUNITINACTIVE_FreeInactiveUnitLists (Source/D2Game/UNIT/SUnitInactive.cpp).
#include "D2Assert.h"

struct HeapInit_1407D0100;
struct IAllocator_415AEB00;

struct Allocator_14037BA80
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};
struct D2MinionListStrc
{
    char unk0x00[0x8];
    D2MinionListStrc* pNext;                // 0x08
};
struct Inner_14037ACD0
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
};
struct D2InactiveMonsterNodeStrc
{
    char unk0x00[0x20];
    D2MinionListStrc* pMinionList;          // 0x20
    Inner_14037ACD0* pMapAI;                // 0x28
    char unk0x30[0x80];
    D2InactiveMonsterNodeStrc* pNext;       // 0xB0
};
struct D2InactiveItemNodeStrc
{
    D2InactiveItemNodeStrc* pNext;          // 0x00
};
struct D2InactiveUnitNodeStrc
{
    char unk0x00[0x30];
    D2InactiveUnitNodeStrc* pNext;          // 0x30
};
struct D2InactiveUnitListStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    D2InactiveItemNodeStrc* pInactiveItems;         // 0x08
    D2InactiveMonsterNodeStrc* pInactiveMonsters;   // 0x10
    D2InactiveUnitNodeStrc* pInactiveUnits;         // 0x18
    D2InactiveUnitListStrc* pNext;                  // 0x20
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0xA9];
    D2InactiveUnitListStrc** pInactiveUnitList;     // 0x1B0
};
struct D2DataTablesStrc
{
    char unk0x000[0x108];
    int actCount;                           // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

inline void FOG_Free(void* pMemory)
{
    sub_00000001407D0100();
    reinterpret_cast<Allocator_14037BA80*>((char*)&allocator)->Free(pMemory);
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void AIGENERAL_FreeAllMinionLists(D2GameStrc* pGame, D2MinionListStrc* pMinionList)
{
    D2MinionListStrc* pNode = pMinionList;
    while (pNode)
    {
        D2MinionListStrc* pNext = pNode->pNext;
        FOG_Free(pNode);
        pNode = pNext;
    }
}

// 0x000000014037ACD0 (inlined)
inline void SUNITINACTIVE_FreeInactiveMonsterNode(D2GameStrc* pGame, D2InactiveMonsterNodeStrc* pNode)
{
    Inner_14037ACD0* pInner = pNode->pMapAI;
    if (pInner)
    {
        sub_00000001407D0100();
        if (pInner->pBuffer)
            reinterpret_cast<Allocator_14037BA80*>((char*)&allocator)->Free(pInner->pBuffer);
        FOG_Free(pInner);
    }
    FOG_Free(pNode);
}

inline void SUNITINACTIVE_FreeInactiveMonsters(D2GameStrc* pGame, D2InactiveUnitListStrc* pList)
{
    D2InactiveMonsterNodeStrc* pCurrent = pList->pInactiveMonsters;
    while (pCurrent)
    {
        D2InactiveMonsterNodeStrc* pNode = pCurrent;
        pCurrent = pCurrent->pNext;
        AIGENERAL_FreeAllMinionLists(pGame, pNode->pMinionList);
        SUNITINACTIVE_FreeInactiveMonsterNode(pGame, pNode);
    }
}

// 0x000000014037BA80
void SUNITINACTIVE_FreeInactiveUnitLists(D2GameStrc* pGame)
{
    for (int i = 0; i < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->actCount; ++i)
    {
        D2InactiveUnitListStrc* pNextList = pGame->pInactiveUnitList[i];
        while (pNextList)
        {
            D2InactiveUnitListStrc* pCurrentList = pNextList;
            pNextList = pCurrentList->pNext;
            D2InactiveUnitNodeStrc* pNextUnit = pCurrentList->pInactiveUnits;
            while (pNextUnit)
            {
                D2InactiveUnitNodeStrc* pUnit = pNextUnit;
                pNextUnit = pNextUnit->pNext;
                FOG_Free(pUnit);
            }
            D2InactiveItemNodeStrc* pItem = pCurrentList->pInactiveItems;
            while (pItem)
            {
                D2InactiveItemNodeStrc* pNextItem = pItem->pNext;
                FOG_Free(pItem);
                pItem = pNextItem;
            }
            SUNITINACTIVE_FreeInactiveMonsters(pGame, pCurrentList);
            FOG_Free(pCurrentList);
        }
    }
}
