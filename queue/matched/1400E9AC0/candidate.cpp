#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;
    int pad4;
    int id;
};

struct D2RosterSubNode
{
    int dwUnitId;
    int pad4;
    D2RosterSubNode* pNext;
};

struct Unit_00000001400E7DA0
{
    char pad0[0x40];
    void* pField40;
    int nId;
    char pad4C[0x2C];
    D2RosterSubNode* pNodes;
    char pad80[0xC8];
    Unit_00000001400E7DA0* pNext;
};

extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

// 0x00000001400E9AC0
void* sub_00000001400E9AC0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);

    int dwUnitId = pUnit->id;
    Unit_00000001400E7DA0* pRoster = g_0000000141ED4900;
    if (dwUnitId == -1)
    {
        return nullptr;
    }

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

    return pRoster ? pRoster->pField40 : nullptr;
}
