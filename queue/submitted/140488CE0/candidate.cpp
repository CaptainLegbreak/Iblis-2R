#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2SkillListStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    unsigned char nSkillMode;                    // 0x10
    char _unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2MonStatsTxt
{
    char unk0x000[0x90];
    short nAiParam0[3];                     // 0x090
    short nAiParam1[3];                     // 0x096
    short nAiParam2[3];                     // 0x09C
    short nAiParam3[3];                     // 0x0A2
    char unk0x0A8[0x11C];
    short nSkill1;                          // 0x1C4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;                 // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x122C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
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

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                 // 0x1C
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

__forceinline void AITACTICS_ChangeMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.nX = 0;
    tModeChange.y = 0;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return false;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30)[nState >> 5] & (1u << (nState & 31))) != 0;
}

void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int y, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x000000014042C5B0
int sub_0000000140488A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int bCountDown);   // 0x0000000140488A30

// A minion that uses its one skill on the nearest target when its time comes (0x140488A30) and the roll allows it.
// 0x0000000140488CE0
void sub_0000000140488CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const int nDifficulty = pAiTickParam->nDifficulty;
    const int nSkillId = pMonStatsTxt->nSkill1;
    const int nMaxDistance = pMonStatsTxt->nAiParam3[nDifficulty];
    if (sub_0000000140488A30(pGame, pUnit, pAiTickParam, 0))
        return;
    D2_ASSERT(pUnit);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId);
    if (!pSkill)
    {
        AITACTICS_ChangeMode(pGame, pUnit, 0);
        return;
    }
    if (STATES_CheckState(pUnit, 12))
        sub_000000014029D1C0(pUnit, 12, 0);
    int nDistance;
    int bCombat;
    D2UnitStrc* pTarget = sub_0000000140415470(pGame, pUnit, &nDistance, &bCombat);
    if (pTarget && nDistance < nMaxDistance)
    {
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->nAiParam0[nDifficulty])
        {
            if (sub_0000000140488A30(pGame, pUnit, pAiTickParam, 1))
                return;
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
            UseSkill(pGame, pUnit, pSkill->nSkillMode, nSkillId, pTarget, 0, 0, 0);
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAiParam1[nDifficulty]);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAiParam2[nDifficulty]);
}
