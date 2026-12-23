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
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x70 - 0x08];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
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
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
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
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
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
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
int sub_00000001404935D0(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6);   // 0x00000001404935D0
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    return nMonsterId >= nRecords ? -1 : nMonsterId;
}
inline int MONSTERSPAWN_CanSpawnMonster(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    nMonsterId = MONSTERS_ValidateMonsterId(nVersion, nMonsterId);
    return sub_00000001404935D0(nVersion, nMonsterId, pRoom, nX, nY, 0);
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
inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, unsigned int nMax)
{
    if (!(nMax & (nMax - 1)))
        return AI_RollUnitSeed(pUnit) & (nMax - 1);
    return AI_RollUnitSeed(pUnit) % nMax;
}
inline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (!(nMax & (nMax - 1)))
        return AI_RollSeed(pSeed) & (nMax - 1);
    return AI_RollSeed(pSeed) % nMax;
}
inline unsigned int SEED_RollLimitedP(D2SeedStrc* pSeed, unsigned int nMax)
{
    unsigned int nResult = 0;
    if (nMax > 0)
    {
        if (nMax & (nMax - 1))
            nResult = AI_RollSeed(pSeed) % nMax;
        else
            nResult = AI_RollSeed(pSeed) & (nMax - 1);
    }
    return nResult;
}
inline void AI_RollTo(D2UnitStrc* pUnit, int nMax, int* pResult)
{
    *pResult = AI_RollUnitSeed(pUnit) % nMax;
}
__forceinline void AITACTICS_IdleRange(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMin, int nRange)
{
    sub_000000014042C5B0(pGame, pUnit, nMin + AI_RollUnitSeed(pUnit) % nRange);
}
inline unsigned long long AI_RollUnitSeed64(D2UnitStrc* pUnit)
{
    return AI_RollUnitSeed(pUnit) % 10;
}
inline int AI_RollRange(D2UnitStrc* pUnit, int nMin, int nMax)
{
    return nMin + AI_RollLimited(pUnit, nMax - nMin);
}

// AITHINK_Fn045_Sarcophagus: lets out a mummy every so often near a target, and dies when its brood is spent.
// 0x00000001404A0A60
void sub_00000001404A0A60(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    const int nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    if (pAiTickParam->nTargetDistance > 25)
    {
        sub_000000014042C5B0(pGame, pUnit, 25);
        return;
    }
    if (pAiControl->dwAiParam[1] > pMonStatsTxt->wAiParam[2][nDifficulty])
    {
        pUnit->dwFlags |= 0x20000;
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return;
    }
    int nElapsed = pGame->frame - pAiControl->dwAiParam[0];
    if (nElapsed < 0)
        nElapsed = -nElapsed;
    if (pMonStatsTxt->nSkill[0] >= 0 && nElapsed >= pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        if (MONSTERSPAWN_CanSpawnMonster(pGame->nVersion, 0xE4, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit)))
        {
            pAiControl->dwAiParam[0] = pGame->frame;
            ++pAiControl->dwAiParam[1];
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
    }
    int nRange = 10;
    int nBase = nRange * 2;   // 20 to 29 frames
    sub_000000014042C5B0(pGame, pUnit, nBase + AI_RollUnitSeed(pUnit) % nRange);
}
