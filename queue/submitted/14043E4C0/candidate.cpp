#include "D2R/SkillLevel.h"
#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x28];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x68];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[7];
    struct D2UnitStrc* pUnit;               // 0x08
    char unk0x10[8];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0xA8];
    int nOwnerType;                        // 0xE8
    int nOwnerId;                           // 0xEC
    char unk0xF0[0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    int nCastId;                            // 0x12C
    char unk0x130[0x18];
    struct UnitEvent* pEvents;              // 0x148
    char unk0x150[0x6D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[7][3];                   // 0x90
    short aSkillParam[3];                   // 0xBA
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int nMinionOwnerType;                   // 0x68
    int nMinionOwnerId;                     // 0x6C
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed;
    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}

__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

struct D2SkillStrc
{
    char pad00[0x40];
    int nSkillLevel;                        // 0x40
    char pad44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
};
struct D2DataTablesStrc
{
    char pad0000[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnk; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same objects under the type names this unit uses
struct Record_1401B7560
{
    char unk0x000[0x2C];
    signed char nGroup;                     // 0x2C
    char unk0x02D[0x1FB];
    unsigned short nManaShift;              // 0x228
    short nMana;                            // 0x22A
    short nManaPerLevel;                    // 0x22C
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014043E2F0(D2GameStrc* pGame, void* pOwner, D2UnitStrc* pUnit, int nSkill, D2AiTickParamStrc* pTick);   // 0x000000014043E2F0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (pUnit && pSkill)
    {
        int nLevel = pSkill->nSkillLevel;
        if (bBonus && pSkill->nOwnerGUID == -1)
            nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
        return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nVersion));
    }
    return 0;
}
inline int SKILLS_GetGroup(unsigned char nVersion, int nSkill)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkill);
    if (!pSkillsTxt)
        return 8;
    return pSkillsTxt->nGroup >= 0 ? pSkillsTxt->nGroup : 8;
}
inline int SKILLS_GetManaCosts(unsigned char nVersion, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkill);
    int nMana = 0;
    D2_ASSERT(pSkillsTxt);
    nMana = pSkillsTxt->nMana;
    nMana += (nLevel - 1) * pSkillsTxt->nManaPerLevel;
    nMana = (nMana << (unsigned char)pSkillsTxt->nManaShift) >> 8;
    if (nMana < 0)
        nMana = 0;
    return nMana;
}
inline int min_t(int a, int b) { return a < b ? a : b; }
inline int max_t(int a, int b) { return a > b ? a : b; }
#define CLAMP(x, lo, hi) (((x) > (lo) ? (x) : (lo)) < (hi) ? ((x) > (lo) ? (x) : (lo)) : (hi))

// Says whether a monster may use this skill now: the target must be of the skill's own kind, and the dearer the skill, the smaller the chance.
// 0x000000014043E4C0
int sub_000000014043E4C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2SkillStrc* pSkill, int nSkill, int nUnused, D2AiTickParamStrc* pTick)
{
    if (!pSkill || !pTarget || !pTick)
        return 0;
    D2AiControlStrc* pAiControl = pTick->pAiControl;
    if (!pAiControl)
        return 0;

    const int nGroup = SKILLS_GetGroup(pGame->nVersion, nSkill);
    if (nGroup != pTarget->dwClassId)
        return 0;
    if (!sub_000000014043E2F0(pGame, pTarget, pUnit, nSkill, pTick))
        return 0;
    const int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);

    if (!nSkill)
        return 1;
    {
        const int nMana
 = SKILLS_GetManaCosts(pGame->nVersion, nSkill, nLevel);
        const int nChance = 100 - nMana * 160 / 100;
        if (SEED_RollLimited(UNITS_GetSeed(pUnit), 100) > nChance)
            return 0;
        if (pAiControl->dwAiParam[0] > pGame->frame)
            return 0;
        const int nMin = CLAMP(pTick->pMonstatsTxt->aSkillParam[1], 1, 128);
        int nMax = CLAMP(pTick->pMonstatsTxt->aSkillParam[2], 1, 256);
        nMax *= 32;
        if (pAiControl->dwAiParam[1] < nMin || pAiControl->dwAiParam[1] > nMax)
            pAiControl->dwAiParam[1] = nMin;
        const int nValue = pAiControl->dwAiParam[1];
        D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
        const int nRoll = SEED_RollLimited(UNITS_GetSeed(pUnit), 100);
        if (SEED_RollLimited(pSeed, nValue) > nRoll)
            return 0;
        const int nUsed = pAiControl->dwAiParam[2];
        pAiControl->dwAiParam[1] += (320 - nUsed) * nMana / (nUsed + 100);
    }
    return 1;
}
