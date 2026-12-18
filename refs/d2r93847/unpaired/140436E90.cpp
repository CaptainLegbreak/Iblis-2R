// 0x0000000140436E90  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex's SKILLS_ApplyDamageToTarget (1.14d, Source/D2Game/Skills/Skills.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2DamageStrc
{
    unsigned int dwHitFlags;                         // +0x00
    unsigned short wResultFlags;                     // +0x04
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid, int bBlock);   // 0x000000014044B930
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void D2GAME_MONSTER_ApplyCriticalDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x00000001405889E0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044A9B0

// 0x0000000140436E90
void SKILLS_ApplyDamageToTarget(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nFlags)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    if (UNITS_GetUnitType(pAttacker) == 3)
    {
        D2UnitStrc* pOwner = sub_0000000140490300_GetOwner(pGame, pAttacker);
        if (pOwner)
        {
            pAttacker = pOwner;
        }
    }

    if (!(pDamage->wResultFlags & 1))
    {
        return;
    }

    const int nBlockFlags = SUNITDMG_ApplyBlockOrDodge(pGame, pAttacker, pDefender, 1, 0);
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

    D2GAME_MONSTER_ApplyCriticalDamage(pAttacker, pDefender, pDamage);

    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, pDamage);
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, pDamage);
}
