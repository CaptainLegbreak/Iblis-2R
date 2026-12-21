#include "D2Assert.h"

// Walks the game's unit hash lists for one unit type (players, monsters or missiles; 128 buckets each) and calls the
// callback on every unit that has neither flag 7 nor flag 186 set; returns the first unit the callback answers 1 for.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2FlagDataStrc
{
    char _unk0x000[0x1C];
    int nState;                             // 0x1C, negative when the flags below apply
    char _unk0x020[0xB30 - 0x20];
    uint32_t aFlags[8];                     // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x004[0x88 - 0x04];
    D2FlagDataStrc* stats;              // 0x88
    char _unk0x090[0x158 - 0x90];
    D2UnitStrc* pListNext;                  // 0x158
    char _unk0x160[0x1BD - 0x160];
    uint8_t tableIndex;                     // 0x1BD
};

struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

inline bool UnitHasFlag_140378CE0(D2UnitStrc* pUnit, int nFlag)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
    {
        uint8_t nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (nFlag < g_aDataTables[nVersion].pDataTables->nFlagCount)
        {
            D2FlagDataStrc* pData = pUnit->stats;
            if (pData && pData->nState < 0 && (pData->aFlags[nFlag >> 5] & (1u << (nFlag & 31))))
                return true;
        }
        break;
    }
    }
    return false;
}

// 0x0000000140378CE0
D2UnitStrc* sub_0000000140378CE0(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pfnCallback);
    D2UnitStrc** ppList;
    if (nUnitType == 0)
        ppList = pGame->pPlayerList;
    else if (nUnitType == 1)
        ppList = pGame->pMonsterList;
    else if (nUnitType == 3)
        ppList = pGame->pMissileList;
    else
        return nullptr;
    for (int i = 0; i < 128; ++ppList, ++i)
    {
        D2UnitStrc* pUnit = *ppList;
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->pListNext;
            if (!UnitHasFlag_140378CE0(pUnit, 7) && !UnitHasFlag_140378CE0(pUnit, 186)
                && pfnCallback(pGame, pUnit, pArg) == 1)
                return pUnit;
            pUnit = pNext;
        }
    }
    return nullptr;
}
