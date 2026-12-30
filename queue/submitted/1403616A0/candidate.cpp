// Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex's SKILLS_ApplyDamageToTarget (1.14d, Source/D2Game/Skills/Skills.cpp).

#include "D2Assert.h"

struct D2DamageStrc;
struct D2DataTables;
struct D2DataTablesSlotStrc;
struct D2GameStrc;
struct D2SeedStrc;
struct D2StatListExStrc;
struct D2UnitStrc;

struct D2DamageStrc
{
    char unk0x00[0x4];
    unsigned short wResultFlags;            // 0x04
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x8];
    unsigned int dwAnimMode;                // 0x0C
    char unk0x10[0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x58];
    D2StatListExStrc* stats;          // 0x88
    char unk0x90[0x48];
    D2GameStrc* pGame;                      // 0xD8
    char unk0xE0[0x8];
    int nOwnerType;                        // 0xE8
    int nOwnerId;                        // 0xEC
    char unk0xF0[0x38];
    unsigned int secondaryFlags;                  // 0x128
    char unk0x12C[0x91];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2DataTables
{
    char unk0x00[0x298];
    int nStatesTxtRecordCount; // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    char unk0x08[0x8];
};

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                          // 0x1C
    char unk0x20[0xad0];
    unsigned int aStateBits[8];             // 0xB30
};

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int SUNITDMG_ApplyDodge(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid);   // 0x0000000140350D20
// iblis: differs the same object under the type this unit uses
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void sub_00000001403D68A0(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x00000001403D68A0
// iblis: differs the same object under the type this unit uses
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014034D310
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014034EBA0

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_CheckState(D2StatListExStrc* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStateBits[(nState >> 5)] & (1 << (nState & 31));
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState >= (int)DATATBLS_GetDataTables(pUnit->nDataSet)->nStatesTxtRecordCount)
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}

// 0x00000001403616A0
void SKILLS_ApplyDamageToTarget(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nFlags)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    if (UNITS_GetUnitType(pAttacker) == 3)
    {
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pAttacker);
        if (pOwner)
        {
            pAttacker = pOwner;
        }
    }

    if (!(pDamage->wResultFlags & 1))
    {
        return;
    }

    const int nBlockFlags = SUNITDMG_ApplyDodge(nullptr, pDefender, 1);
    if (nBlockFlags & 2)
    {
        pDamage->wResultFlags |= 0x100;
    }

    if (nBlockFlags & 4)
    {
        pDamage->wResultFlags |= 0x80;
    }

    if (nBlockFlags & 0x10)
    {
        pDamage->wResultFlags |= 0x8000;
    }

    if (nBlockFlags & 1)
    {
        pDamage->wResultFlags |= 0x10;
    }

    if (nBlockFlags)
    {
        pDamage->wResultFlags &= ~1;
    }

    if (pDamage->wResultFlags & 1 && !STATES_CheckState(pDefender, 54))
    {
        pDamage->wResultFlags |= 4;
    }

    sub_00000001403D68A0(pAttacker, pDefender, pDamage);

    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, pDamage);
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, pDamage);
}
