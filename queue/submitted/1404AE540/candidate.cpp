struct Game { char pad000[0x170]; int nFrame; };
struct Unit;
struct AiParams_1404AE540
{
    char pad00[0x44];
    int nNextFrame;                         // 0x44
    int nUses;                              // 0x48
};
struct MonStats_1404AE540
{
    char pad000[0x90];
    short aMaxUses[3];                      // 0x90
    short aLimit[3];                        // 0x96
    short aCooldown[3];                     // 0x9C
    short aRange[3];                        // 0xA2
    char pad0A8[0x1C4 - 0xA8];
    short nSkill;                           // 0x1C4
    char pad1C6[0xE];
    unsigned char nSkillMode;               // 0x1D4
};
struct Args_1404AE540
{
    AiParams_1404AE540* pParams;            // 0x00
    char pad08[8];
    Unit* pTarget;                          // 0x10
    char pad18[8];
    int nDistance;                          // 0x20
    char pad24[4];
    MonStats_1404AE540* pMonStats;          // 0x28
    char pad30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct Count{char pad[0x34];int value;char pad38[0x38];};
struct Param2_1404AE460 { Unit* value; };

void sub_0000000140414A50(Game*, Unit*, void*, void*, int); // 0x0000000140414A50
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(Game*, Unit*, int); // 0x000000014042C5B0
int sub_00000001404AE460(Game* game, Unit* self, Param2_1404AE460 unit_p, Count* count);   // 0x00000001404AE460

// Monster AI: while it has uses left and the target is in range and the cooldown is over, counts the units around it
// and, when fewer than the limit, uses its skill on the target and restarts the cooldown; otherwise waits.
// 0x00000001404AE540
void sub_00000001404AE540(Game* pGame, Unit* pUnit, Args_1404AE540* pArgs)
{
    MonStats_1404AE540* pMonStats = pArgs->pMonStats;
    unsigned char nDifficulty = pArgs->nDifficulty;
    AiParams_1404AE540* pParams = pArgs->pParams;
    Unit* pTarget = pArgs->pTarget;
    if (pParams->nUses >= pMonStats->aMaxUses[nDifficulty])
        return;
    if (pArgs->nDistance > pMonStats->aRange[nDifficulty] || pGame->nFrame < pParams->nNextFrame)
    {
        sub_000000014042C5B0(pGame, pUnit, pMonStats->aLimit[nDifficulty]);
        return;
    }
    Count tCount;
    tCount.value = 0;
    sub_0000000140414A50(pGame, pUnit, &tCount, sub_00000001404AE460, 1);
    if (pMonStats->nSkill >= 0 && tCount.value < pMonStats->aLimit[nDifficulty])
    {
        pParams->nNextFrame = pGame->nFrame + pMonStats->aCooldown[nDifficulty];
        ++pParams->nUses;
        UseSkill(pGame, pUnit, pMonStats->nSkillMode, pMonStats->nSkill, pTarget, 0, 0, 0);
    }
    else
    {
        sub_000000014042C5B0(pGame, pUnit, pMonStats->aLimit[nDifficulty]);
    }
}
