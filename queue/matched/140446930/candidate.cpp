#include "D2R/SkillLevel.h"
#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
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
    D2AiControlStrc* pAiControl;            // 0x30
    struct D2PathInfoStrc* pPathInfo;         // 0x38
    char unk0x48[0x68 - 0x40];
    int nState;                             // 0x68
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x70 - 0x8];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0xD8 - 0x90];
    D2GameStrc* pUnkD8;                     // 0xD8
    char unk0xE0[0x100 - 0xE0];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x4];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
struct Skill;
Skill* SKILLS_AddSkill(Unit*, int);   // 0x0000000140248D50
inline void AITACTICS_UseSkill_Inline(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x8];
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
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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
__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x1500 - 0xF9C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2SkillsTxtRecord
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtRecord* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x2C - 0x10];
    int nTargetType;                        // 0x2C
    char unk0x30[0x40 - 0x30];
    int nSkillLevel;                        // 0x40
    char unk0x3C[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    char unk0x48[0x54 - 0x50];
    int bExcludeFromHighest;                // 0x54
};
inline D2SkillStrc* SKILLS_GetOwnSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (true)
    {
        if (!pSkill)
            return nullptr;
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            break;
        pSkill = pSkill->pNextSkill;
    }
    return pSkill;
}
inline D2SkillStrc* SKILLS_FindOwnSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pUnit, nSkillId);
    if (pSkill)
        return pSkill;
    return nullptr;
}
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, short nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}
void SKILLS_RefreshSkill(Unit*, int, int);   // 0x0000000140248460

// Gives the unit its summoning skill at a set level, casts it below itself, and notes when it may do so again.
// 0x0000000140446930
void sub_0000000140446930(D2UnitStrc* pUnit, int nValue, D2AiTickParamStrc* pAiTickParam)
{
    D2_ASSERT(pUnit);
    D2SkillStrc* pOwnSkill = SKILLS_FindOwnSkill(pUnit, 286);
    if (!pOwnSkill)
        pOwnSkill = (D2SkillStrc*)SKILLS_AddSkill((Unit*)pUnit, 286);
    if (pOwnSkill)
        pOwnSkill->nSkillLevel = 1;
    SKILLS_RefreshSkill((Unit*)pUnit, 286, 0);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, 286);
    D2_ASSERT(pSkill);
    pSkill->nTargetType = nValue;
    D2GameStrc* pGame = pUnit->pUnkD8;
    const int nY = CLIENTS_GetUnitY(pUnit) + 13;
    const int nX = CLIENTS_GetUnitX(pUnit);
    AITACTICS_UseSkill_Inline(pGame, pUnit, 10, 286, nullptr, nX, nY);
    ++pAiTickParam->pAiControl->dwAiParam[0];
    pAiTickParam->pAiControl->dwAiParam[2] = pGame->frame + 100;
    pAiTickParam->pAiControl->dwAiParam[1] |= 2;
    pAiTickParam->pAiControl->dwAiParam[1] &= ~1;
}
