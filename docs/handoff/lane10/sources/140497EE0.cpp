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
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_000000014042C720(Game* game, Unit* unit, int delay);   // 0x000000014042C720
struct Game_14049DED0;
struct Unit_14049DED0;
struct AiData_14049DED0;
void sub_0000000140441530(Game_14049DED0* pGame, Unit_14049DED0* pUnit, AiData_14049DED0* pAiControl, int nAiState);   // 0x0000000140441530
inline D2UnitStrc* GetTargetUnit(D2PathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}
// The unit the monster's path leads to, unless that is the monster itself.
inline D2UnitStrc* GetPathTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = GetTargetUnit(pUnit->pPath);
    return pTarget != pUnit ? pTarget : nullptr;
}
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
AiCommand* sub_0000000140339B40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCommand);   // 0x0000000140339B40

// AI think: told to, the monster casts its skill at what its path leads to and waits 30 frames; otherwise it goes back to
// its earlier state.
// 0x0000000140497EE0
void sub_0000000140497EE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    AiCommand* pCommand = sub_0000000140339B40(pGame, pUnit, 10);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (pCommand->bDone)
    {
        D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
        if (pMonStatsTxt->nSkill1 >= 0)
        {
            sub_0000000140378760(pGame, pUnit);
            D2_ASSERT(pUnit);
            UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, (Unit*)GetPathTarget(pUnit), 0, 0, 0);
            sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 30);
            pCommand->bDone = 0;
            return;
        }
    }
    const int nSaved = pAiControl->dwAiParam[2];
    sub_0000000140441530((Game_14049DED0*)pGame, (Unit_14049DED0*)pUnit, (AiData_14049DED0*)pAiControl, *(int*)pAiControl);
    pAiControl->dwAiParam[2] = nSaved;
    sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 1);
}
