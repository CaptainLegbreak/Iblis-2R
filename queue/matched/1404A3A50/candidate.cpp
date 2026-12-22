struct Game { char pad000[0x170]; unsigned int nFrame; };
struct Pet_1404A3A50 { char nType; char pad01[0x37]; Pet_1404A3A50* pNext; };
struct Unit { int type; char pad04[0x144]; Pet_1404A3A50* pPets; };
struct AiParams_1404A3A50
{
    int nType;                              // 0x00
    char pad04[0x48];
    int nSteps;                             // 0x4C
};
struct MonStats_1404A3A50
{
    char pad000[0x1C4];
    short nSkill;                           // 0x1C4
    char pad1C6[0xE];
    unsigned char nSkillMode;               // 0x1D4
};
struct Args_1404A3A50
{
    AiParams_1404A3A50* pParams;            // 0x00
    char pad08[8];
    Unit* pTarget;                          // 0x10
    char pad18[0x10];
    MonStats_1404A3A50* pMonStats;          // 0x28
};

void sub_0000000140441530(Game* pGame, Unit* pUnit, AiParams_1404A3A50* pParams, int nParam);   // 0x0000000140441530
// iblis: differs this unit declares it on its own view of the same types
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
struct Unit_140335020;
struct Game_140335020;
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020
void sub_000000014049A5E0(Game* pGame, Unit* pUnit);   // 0x000000014049A5E0
void EVENT_SetEvent(Game* game, Unit* unit, int type, unsigned int frame, int param, int extra, int flags);   // 0x0000000140336780

__forceinline void UpdatePets_1404A3A50(Game* pGame, Unit* pUnit)
{
    if (pUnit)
    {
        for (Pet_1404A3A50* pPet = pUnit->pPets; pPet; )
        {
            Pet_1404A3A50* pNext = pPet->pNext;
            if (pPet->nType == 2)
                sub_0000000140335020((Game_140335020*)pGame, (Unit_140335020*)pPet);
            pPet = pNext;
        }
    }
}

// Monster AI step: outside AI types 10 and 11, a monster with a skill uses it on the target once it has taken two
// steps; otherwise runs the shared step, updates its type-2 pets and schedules the next AI event.
// 0x00000001404A3A50
void sub_00000001404A3A50(Game* pGame, Unit* pUnit, Args_1404A3A50* pArgs)
{
    AiParams_1404A3A50* pParams = pArgs->pParams;
    if ((unsigned)(pParams->nType - 10) > 1)
    {
        MonStats_1404A3A50* pMonStats = pArgs->pMonStats;
        short nSkill = pMonStats->nSkill;
        if (nSkill >= 0 && pParams->nSteps >= 2)
        {
            UseSkill(pGame, pUnit, pMonStats->nSkillMode, nSkill, pArgs->pTarget, 0, 0, 0);
            pParams->nSteps = 1;
            sub_000000014049A5E0(pGame, pUnit);
            return;
        }
        sub_0000000140441530(pGame, pUnit, pParams, pParams->nType);
        UpdatePets_1404A3A50(pGame, pUnit);
    }
    else
    {
        sub_0000000140441530(pGame, pUnit, pParams, pParams->nType);
        UpdatePets_1404A3A50(pGame, pUnit);
    }
    EVENT_SetEvent(pGame, pUnit, 2, pGame->nFrame + 1, 0, 0, 0);
}
