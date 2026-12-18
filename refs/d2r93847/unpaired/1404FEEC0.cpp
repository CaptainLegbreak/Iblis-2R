// 0x00000001404FEEC0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Frees the player's pet list: runs 0x140501120 over the entry of every pet type from 1
// (type 7 flagged), then frees the list's two arrays (allocated with a count before them) and the list itself.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetNodeStrc
{
    unsigned char pad0000[0x04];
    int nPetId;                                        // +0x04
    unsigned char pad0008[0x18 - 0x08];
    D2PlayerPetNodeStrc* pNext;                        // +0x18
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;                        // +0x00
    int nValue;                                        // +0x08
    unsigned char pad000C[0x04];
    D2PlayerPetEntryStrc* pLinked;                     // +0x10
    D2PlayerPetEntryStrc* pNext;                       // +0x18
};

struct D2PlayerPetListStrc
{
    unsigned char* pEntryBlock;                        // +0x00
    unsigned char* pNodeBlock;                         // +0x08
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;                     // +0x98
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0
void sub_0000000140501120(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int bFlag1, int bFlag2);   // 0x0000000140501120

struct D2MemoryPool;

struct D2MemoryPoolVTable
{
    void (*pReserved[4])();
    void (*pfFree)(D2MemoryPool* pPool, void* pBlock);   // +0x20
};

struct D2MemoryPool
{
    const D2MemoryPoolVTable* pVTable;
};

void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2MemoryPool* sub_0000000140A20C80();   // 0x0000000140A20C80

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline void PLAYERPETS_FreeArray(unsigned char* const& rArray)
{
    sub_0000000140A20BB0();
    unsigned char* pArray = rArray;
    if (pArray)
    {
        D2MemoryPool* pPool = sub_0000000140A20C80();
        pPool->pVTable->pfFree(pPool, pArray - 8);
    }
}

// 0x00000001404FEEC0
void sub_00000001404FEEC0_FreePets(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 496 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return;
    }

    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        sub_0000000140501120(pGame, pPlayer, sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType), nPetType == 7, 0);
    }

    PLAYERPETS_FreeArray(pPetList->pNodeBlock);
    PLAYERPETS_FreeArray(pPetList->pEntryBlock);
    sub_0000000140A20BB0();
    D2MemoryPool* pPool = sub_0000000140A20C80();
    pPool->pVTable->pfFree(pPool, pPetList);
    pPlayerData->pPetList = nullptr;
}
