#include "D2Assert.h"

struct D2UnitStrc;
struct EventArgs_1400CCE90
{
    int nEnable;        // 0x00
    int nUnused04;      // 0x04
    int nValue;         // 0x08
};
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90

struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x78 - 0x4C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

#pragma pack(push, 1)
struct Event_1400FAA70
{
    unsigned char nUnk0;                    // 0x00
    unsigned char bSkipUnit;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nEvent;                   // 0x06
    unsigned short nArg0;                   // 0x07
    unsigned short nArg2;                   // 0x09
    unsigned char nArg4;                    // 0x0B
    unsigned char nValue;                   // 0x0C
};
#pragma pack(pop)

// The unit lookup of 0x00000001400E7DA0, inlined here.
static bool HasNode(Unit_00000001400E7DA0* pUnit, int nId)
{
    if (pUnit->nId == nId)
        return true;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}

static Unit_00000001400E7DA0* FindUnit(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141ED4900;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}

// Hands the event to the unit event dispatcher, then, unless told not to, stores the event's value at +0x4C of the
// unit with the event's id.
// 0x00000001400FAA70
void sub_00000001400FAA70(D2UnitStrc* pUnit, const Event_1400FAA70* pEvent)
{
    int nUnitId = pEvent->nUnitId;
    D2_ASSERT(pUnit);
    int aData[14] = {};
    aData[0] = pEvent->nArg0;
    aData[2] = pEvent->nArg2;
    aData[4] = pEvent->nArg4;
    sub_00000001400CCE90(pEvent->nEvent, pUnit, reinterpret_cast<EventArgs_1400CCE90*>(aData), 1, 0);
    if (!pEvent->bSkipUnit)
    {
        Unit_00000001400E7DA0* pFound = FindUnit(nUnitId);
        if (pFound)
            *reinterpret_cast<int*>(reinterpret_cast<char*>(pFound) + 0x4C) = pEvent->nValue;
    }
}
