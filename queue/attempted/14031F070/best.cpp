#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Triple_1402E2DC0
{
    double a;
    double b;
    double c;
};

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nCount_2D0;                         // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct State_14031F070
{
    char unk0x00[0x1C];
    int nState;                             // 0x1C
    char unk0x20[0xB30 - 0x20];
    unsigned int aStateFlags[8];            // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x88 - 0x04];
    State_14031F070* pState;                // 0x88
    char unk0x90[0x1BD - 0x90];
    uint8_t nVersion;                       // 0x1BD
};

struct Game_14031F070
{
    char unk0x00[0x106];
    uint8_t nVersion;                       // 0x106
};

int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
void sub_00000001402E2DC0(uint8_t nVersion, unsigned int nId, void* pUnused, Triple_1402E2DC0* pOut);   // 0x00000001402E2DC0

__forceinline int StatesCount_14031F070(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nCount_2D0;
}

__forceinline bool CheckState_14031F070(D2UnitStrc* pUnit, int nState)
{
    if (nState >= StatesCount_14031F070(*(volatile uint8_t*)&pUnit->nVersion))
        return false;
    State_14031F070* pStates = pUnit->pState;
    if (!pStates || pStates->nState >= 0)
        return false;
    if (pStates->aStateFlags[nState >> 5] & (1u << (nState & 31)))
        return true;
    return false;
}

struct Context_14031F070
{
    D2UnitStrc** ppUnit;                    // 0x00
    Game_14031F070** ppGame;                // 0x08

    Triple_1402E2DC0 GetValue();
};

// The player's form-based 24-byte value, or zero when there is no player or one of two states blocks it.
// 0x000000014031F070
Triple_1402E2DC0 Context_14031F070::GetValue()
{
    Triple_1402E2DC0 tResult = {};
    D2UnitStrc* pUnit = *ppUnit;
    if (!pUnit || pUnit->dwUnitType != 0)
        return tResult;
    if (CheckState_14031F070(pUnit, 186) || CheckState_14031F070(pUnit, 7))
        return tResult;
    int nId = sub_000000014027F560(pUnit, 3, (*ppGame)->nVersion != 1);
    sub_00000001402E2DC0((*ppGame)->nVersion, nId, *ppGame, &tResult);
    return tResult;
}
