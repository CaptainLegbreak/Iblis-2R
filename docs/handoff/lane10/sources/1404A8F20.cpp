#include "D2Assert.h"
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2SkillListStrc* pSkills;        // 0x40
    char unk0x48[0x70 - 0x48];
    int nAiState;                           // 0x70
};
struct D2PathStrc
{
    char unk0x00[0x70];
    struct D2UnitStrc* pTargetUnit;         // 0x70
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
    char unk0x40[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
inline unsigned int ITEMS_RollRandomNumber(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SEED_RollRandomNumber(&pUnit->pSeed);
}
inline int RollPercent(D2UnitStrc* pUnit)
{
    return ITEMS_RollRandomNumber(pUnit) % 100;
}
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0x1D4 - 0x1C6];
    unsigned char nSkill1Mode;              // 0x1D4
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
// The monster attacks a target in the given mode.
inline void Attack(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
struct AiCommand
{
    void* unk0x00;                          // 0x00
    void* unk0x08;                          // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int nTargetId;                          // 0x18
    unsigned char bDone;                    // 0x1C
    AiCommand* pNext;                       // 0x20
    void* unk0x28;                          // 0x28
};
void sub_00000001403399D0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand);   // 0x00000001403399D0
inline bool IsLeader(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return false;
    return pUnit->pMonsterData->nAiState == 3 || pUnit->pMonsterData->nAiState == 19;
}

// AI think: a monster in state 3 or 19 sends its target on to its group; then it attacks, walks or idles by its AI parameters.
// 0x00000001404A8F20
void sub_00000001404A8F20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (IsLeader(pUnit))
    {
        AiCommand tCommand;
        tCommand.nCommand = 1;
        tCommand.nTargetType = pTarget ? pTarget->dwUnitType : 6;
        tCommand.nTargetId = pTarget ? pTarget->dwUnitId : -1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        if (!bCombat)
            sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        else
            Attack(pGame, pUnit, 4, pTarget);
        return;
    }
    const int nRoll = RollPercent(pUnit);
    if (bCombat)
    {
        if (nRoll < pMonStatsTxt->wAiParam[0][nDifficulty])
            Attack(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[2][nDifficulty]);
        return;
    }
    if (nRoll < pMonStatsTxt->wAiParam[1][nDifficulty])
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
    else
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[3][nDifficulty]);
}
