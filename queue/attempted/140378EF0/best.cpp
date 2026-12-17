// Calls pfnCallback(pGame, pPlayer, pArg) for every player in the game's player lists, skipping players in state 7
// or state 186 (STATES_CheckState, inlined by LTCG).
#include "D2Assert.h"

struct StatList
{
    char _unk0x00[0x1C];
    int dwFlags;                                     // +0x1C  (negative: an extended stat list)
    char _unk0x20[0xB10];
    unsigned int StatFlags[1];                       // +0xB30  one bit per states.txt row
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x84];
    StatList* stats;                                 // +0x88
    char _unk0x90[0xC8];
    D2UnitStrc* pListNext;                           // +0x158
    char _unk0x160[0x5D];
    unsigned char tableIndex;                        // +0x1BD
};

struct D2GameStrc
{
    char _unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];                    // +0x2230
};

struct D2DataTablesStrc
{
    char _unk0x000[0x2D0];
    int nFlagCount;                                  // +0x2D0  states.txt rows
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// D2MOO's STATES_CheckState (MIT), inlined here by LTCG. The retail code tests the bit with a constant mask: the
// mask table (g_dwBitMasks) was folded at link time, so it is written as a shift.
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
    {
        return 0;
    }
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
        {
            const unsigned char nVersion = pUnit->tableIndex;
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            if (nState < g_aDataTables[nVersion].pDataTables->nFlagCount)
            {
                StatList* pStatList = pUnit->stats;
                if (pStatList && pStatList->dwFlags < 0)
                {
                    return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
                }
            }
            break;
        }
        }
    }
    return 0;
}

inline D2UnitStrc* UNITS_GetNextPlayer(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pListNext;
}

typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);

// 0x0000000140378EF0
void sub_0000000140378EF0(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg)
{
    D2UnitStrc** ppList = pGame->pPlayerList;
    D2_ASSERT(pGame && pfnCallback);

    for (int i = 0; i < 128; ++ppList, ++i)
    {
        D2UnitStrc* pPlayer = *ppList;
        while (pPlayer)
        {
            if (!STATES_CheckState(pPlayer, 7) && !STATES_CheckState(pPlayer, 186))
            {
                pfnCallback(pGame, pPlayer, pArg);
            }
            pPlayer = UNITS_GetNextPlayer(pPlayer);
        }
    }
}
