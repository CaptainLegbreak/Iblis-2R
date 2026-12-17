#include "D2Assert.h"

struct D2PlayerDataStrc_1400E99F0
{
    char szName[0x10];                      // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int pad4;
    int id;                                 // 0x08
    int padC;
    D2PlayerDataStrc_1400E99F0* pPlayerData;  // 0x10
};

struct D2RosterSubNode
{
    int dwUnitId;
    int pad4;
    D2RosterSubNode* pNext;
};

struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;                                // 0x48
    char pad4C[0x2C];
    D2RosterSubNode* pNodes;                // 0x78
    char pad80[0x2A];
    char szName[0x9E];                      // 0xAA
    Unit_00000001400E7DA0* pNext;           // 0x148
};

extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

// Returns the player's name: the roster entry's copy when the player is in the roster, otherwise the player data's.
// 0x00000001400E99F0
const char* sub_00000001400E99F0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);

    int dwUnitId = pUnit->id;
    Unit_00000001400E7DA0* pRoster = g_0000000141ED4900;
    if (dwUnitId != -1)
    {
        while (pRoster)
        {
            if (pRoster->nId == dwUnitId)
            {
                break;
            }

            D2RosterSubNode* pNode = pRoster->pNodes;
            while (pNode)
            {
                if (pNode->dwUnitId == dwUnitId)
                {
                    break;
                }
                pNode = pNode->pNext;
            }

            if (pNode)
            {
                break;
            }

            pRoster = pRoster->pNext;
        }

        if (pRoster)
        {
            return pRoster->szName;
        }
    }

    D2_ASSERT(pUnit->pPlayerData);
    return pUnit->pPlayerData->szName;
}
