// 0x000000014042D020  Source/D2Game/Player/PlrModes.cpp
// Adapted from Iblis-Codex StartModeID (1.14d, Source/D2Game/PLAYER/PlrModes.cpp) and D2MOO (MIT): starts a player
// mode aimed at a unit. D2R lets the skill redirect its target first, refuses a melee skill out of reach, counts
// the skill use and returns whether the mode was refused.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char nFlags24;                          // +0x24
    char _unk0x25[0x2];
    unsigned char nFlags27;                          // +0x27
    unsigned char nFlags28;                          // +0x28
};

typedef void (*PLRMODESTARTID)(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nMode, D2UnitStrc* pTarget);

struct D2PlayerModeChartStrc
{
    PLRMODESTARTID pfnStartID;                       // +0x00
    void* pfnStartXY;                                // +0x08
    void* pfnDo;                                     // +0x10
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0
extern const D2PlayerModeChartStrc g_0000000141D18FB8[];   // 0x0000000141D18FB8

int sub_000000014033E080(D2SkillStrc* skill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line the getter ignores
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001404F6110(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SkillStrc** ppSkill, int* pTargetGUID, int* pUnitType, int nArg6, int* pMode, int* pArg8);   // 0x00000001404F6110
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void LOG_11100(int nThreadId, int nLogLevel, int nComponent, int nSubsystem, const char* szContext, int nSequence, const char* szFormat, ...);   // 0x000000014035E780
int sub_000000014042BFB0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nMode, D2SkillStrc* pSkill, int nArg5);   // 0x000000014042BFB0
int sub_000000014033F790(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033F790
int sub_000000014034A7D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034A7D0
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
bool sub_000000014034CE40(D2UnitStrc* pUnit);   // 0x000000014034CE40
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue);   // 0x000000014034F430
// D2RLoader redirected this call to D2RCore (0x143E2B64C); the original callee is unknown, so it has no marker.
int sub_0000000143E2B64C_Unknown(D2GameStrc* pGame);

// 0x000000014042D020
int StartModeID(D2GameStrc* ptGame, D2UnitStrc* pPlayer, D2SkillStrc* pSkill, int nMode, int nUnitType, int nTargetGUID, int bAllowReEnter, int nUnk)
{
#line 2359 "D2Game\\src\\Player\\PlrModes.cpp"
    D2_ASSERT(ptGame);
    bool bPassive = false;
    bool bMelee = false;
    if (pSkill)
    {
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(ptGame->nDataSet, sub_000000014033E080(pSkill, "D2Game\\src\\Player\\PlrModes.cpp", 2366));
        if (pSkillsTxtRecord)
        {
            bPassive = (pSkillsTxtRecord->nFlags24 & static_cast<unsigned char>(gdwBitMasks[4])) != 0;
            bMelee = (pSkillsTxtRecord->nFlags27 & static_cast<unsigned char>(gdwBitMasks[6])) || (pSkillsTxtRecord->nFlags28 & static_cast<unsigned char>(gdwBitMasks[7]));
        }
    }

    if (pSkill && !bPassive)
    {
        int nNewMode = nMode;
        const int nResult = sub_00000001404F6110(ptGame, pPlayer, &pSkill, &nTargetGUID, &nUnitType, 0, &nNewMode, &nUnk);
        if (nResult)
        {
            return nResult;
        }

        nMode = nNewMode;
    }

    D2UnitStrc* pTarget = SUNIT_GetServerUnit(ptGame, nUnitType, nTargetGUID);
    if (!pTarget)
    {
        LOG_11100(1, 2, 4, 4, "D2Game\\src\\Player\\PlrModes.cpp", 2392, "StartModeID: Bad Target");
        return 1;
    }

    const int nRefused = sub_000000014042BFB0(ptGame, pPlayer, nMode, pSkill, bAllowReEnter);
    if (nRefused)
    {
        return nRefused;
    }

    if (pSkill && !bPassive && bMelee && sub_000000014033F790(pPlayer, pSkill) == 1)
    {
        const int nReach = sub_000000014034A7D0(pPlayer, pTarget);
        if (!sub_0000000140348650(pPlayer, pTarget, nReach, 0))
        {
            return 1;
        }
    }

    if (sub_000000014034CE40(pPlayer))
    {
        STATLIST_SetUnitStat(pPlayer, 183, ptGame->dwGameFrame, 0);
    }

    if (pSkill)
    {
        if (!bPassive)
        {
            STATLIST_SetUnitStat(pPlayer, 328, STATLIST_GetUnitBaseStat(pPlayer, 328, 0) + 1, 0);
        }

        if (pSkill)
        {
            sub_000000014034F430(pPlayer, pSkill, sub_0000000143E2B64C_Unknown(ptGame));
        }
    }

    g_0000000141D18FB8[nMode].pfnStartID(ptGame, pPlayer, nMode, pTarget);
    return 0;
}
