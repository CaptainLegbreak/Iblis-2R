#include "D2Assert.h"
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                           // 0x008
    char pad00C[0x138 - 0x0C];
    unsigned long long nFarSince;           // 0x138
};
struct Unit_140067700
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    char _unk0x0C[0x14C];
    Unit_140067700* pListNext;              // 0x158
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_0000000140069B10(Unit_140067700* pUnit);   // 0x0000000140069B10

inline void RemoveUnit_1400CFC10(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType)
{
    Unit_140067700** ppHead = &ppTable[nBucket];
    Unit_140067700* pPrevious = nullptr;
    for (Unit_140067700* pUnit = *ppHead; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId && pUnit->nUnitType == nUnitType)
        {
            if (!pPrevious)
                *ppHead = pUnit->pListNext;
            else
                pPrevious->pListNext = pUnit->pListNext;
            sub_0000000140069B10(pUnit);
            return;
        }
        pPrevious = pUnit;
    }
}

// Looks at the object about once a second and drops it when the player is too far away; false when it's gone.
// 0x00000001400CFC10
bool sub_00000001400CFC10(Unit* pUnit)
{
    const long long nNow = GetTickCount64();
    if (pUnit->nFarSince)
    {
        if (static_cast<long long>(nNow - pUnit->nFarSince) <= 1000)
            return true;
        if (UNITS_GetDistanceToOtherUnit(reinterpret_cast<D2UnitStrc*>(pUnit), reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex))) > 25)
        {
            RemoveUnit_1400CFC10(reinterpret_cast<Unit_140067700**>(&g_0000000141DD0B10[2]), pUnit->id & 0x7F, pUnit->id, 2);
            return false;
        }
    }
    pUnit->nFarSince = nNow;
    return true;
}
