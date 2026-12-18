// 0x00000001405AF3A0  Source/D2Game/Ai/AiThink2.cpp
// Adapted from Iblis-Codex's AITHINK_TargetCallback_GreaterMummy (1.14d, Source/D2Game/Ai/AiThink2.cpp).

#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MonStatsTxt
{
    char _unk0x00[0x3D];
    unsigned char nMonStatsFlags3D;                  // +0x3D
};

struct D2GreaterMummyAiCallbackArgStrc
{
    D2UnitStrc* pReviveTarget;                       // +0x00
    D2UnitStrc* pHealTarget;                         // +0x08
    char _unk0x10[0x10];
    int nMaxDistance;                                // +0x20
    char _unk0x24[0x4];
    unsigned char bRadament;                         // +0x28
    char _unk0x29[0x7];
    unsigned char bNormal;                           // +0x30
    char _unk0x31[0x3];
    int nHealReviveCounter;                          // +0x34
    int nCounter;                                    // +0x38
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001402F32D0(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402F32D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
int sub_00000001403500E0(D2UnitStrc* pUnit);   // 0x00000001403500E0
int STATES_CheckStateMaskUdeadOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336300
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
int MONSTERS_IsUndead(D2UnitStrc* pUnit);   // 0x00000001403AF2C0
bool sub_000000014038E870(D2UnitStrc* pUnit, unsigned int nFlag);   // 0x000000014038E870
int sub_00000001405AB610(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001405AB610
// iblis: differs the call passes the attacker and the target (rcx, rdx)
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_0000000140335F10(D2UnitStrc* pUnit);   // 0x0000000140335F10
int STATES_CheckStateMaskAuraOnUnit(D2UnitStrc* pUnit);   // 0x0000000140335F40
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4D20(D2UnitStrc* pUnit);   // 0x00000001402F4D20

// 0x00000001405AF3A0
D2UnitStrc* AITHINK_TargetCallback_GreaterMummy(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pCallbackArg)
{
    D2GreaterMummyAiCallbackArgStrc* pArg = (D2GreaterMummyAiCallbackArgStrc*)pCallbackArg;
    if (UNITS_GetUnitType(pTarget) != 1 || pUnit == pTarget || !sub_00000001402F32D0(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget) == 2
        || !sub_00000001403500E0(pTarget) || STATES_CheckStateMaskUdeadOnUnit(pTarget))
    {
        return nullptr;
    }

#line 1993 "D2Game\\src\\Ai\\AiThink2.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
    if (pArg->bRadament)
    {
        if (!MONSTERS_IsUndead(pTarget))
        {
            return nullptr;
        }
    }
    else
    {
        if (!(pMonStatsTxtRecord->nMonStatsFlags3D & gdwBitMasks[3]))
        {
            return nullptr;
        }
    }

    if (!pArg->bNormal && sub_000000014038E870(pTarget, 8) || sub_00000001405AB610(pUnit, pTarget) > pArg->nMaxDistance)
    {
        return nullptr;
    }

    ++pArg->nCounter;
    if (UNITS_GetUnitMode(pTarget) == 12 && !sub_0000000140335F10(pTarget) && !STATES_CheckStateMaskAuraOnUnit(pTarget))
    {
        pArg->pReviveTarget = pTarget;
        ++pArg->nHealReviveCounter;
        return nullptr;
    }

    const int nHitpoints = STATLIST_UnitGetStatValue(pTarget, 6, 0);
    if (sub_00000001402F4D20(pTarget) != nHitpoints && UNITS_GetUnitMode(pTarget))
    {
        pArg->pHealTarget = pTarget;
        ++pArg->nHealReviveCounter;
    }

    return nullptr;
}
