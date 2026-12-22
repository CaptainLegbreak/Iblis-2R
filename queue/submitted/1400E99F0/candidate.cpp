#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;
    int pad4;
    int id;
    int pad0C;
    char* pPlayerData;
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
    int nId;
    char pad4C[0x2C];
    D2RosterSubNode* pNodes;
    char pad80[0xAA - 0x80];
    char szName[0x148 - 0xAA];
    Unit_00000001400E7DA0* pNext;
};

extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

inline bool HasNode_1400E99F0(D2RosterSubNode* pNode, int dwUnitId)
{
    while (pNode)
    {
        if (pNode->dwUnitId == dwUnitId)
        {
            return true;
        }
        pNode = pNode->pNext;
    }
    return false;
}
inline Unit_00000001400E7DA0* FindRoster_1400E99F0(int dwUnitId)
{
    Unit_00000001400E7DA0* pRoster = g_0000000141ED4900;
    if (dwUnitId == -1)
    {
        return nullptr;
    }
    while (pRoster)
    {
        if (pRoster->nId == dwUnitId || HasNode_1400E99F0(pRoster->pNodes, dwUnitId))
        {
            break;
        }
        pRoster = pRoster->pNext;
    }
    return pRoster;
}
// The player's name: from the roster when listed there, else the unit's own player data.
// 0x00000001400E99F0
char* sub_00000001400E99F0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    Unit_00000001400E7DA0* pRoster = FindRoster_1400E99F0(pUnit->id);
    if (pRoster)
    {
        return pRoster->szName;
    }
    D2_ASSERT(pUnit->pPlayerData);
    return pUnit->pPlayerData;
}
