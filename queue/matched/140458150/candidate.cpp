struct Game { char pad000[0x170]; unsigned int nFrame; };
struct Pet_140458150 { char nType; char pad01[0x37]; Pet_140458150* pNext; };
struct Unit { int type; char pad04[0x144]; Pet_140458150* pPets; };
struct AiParams_140458150
{
    int nType;                              // 0x00
    char pad04[0x48];
    int nSteps;                             // 0x4C
};
struct MonStats_140458150
{
    char pad000[0x1C4];
    short nSkill;                           // 0x1C4
    char pad1C6[0xE];
    unsigned char nSkillMode;               // 0x1D4
};
struct Args_140458150
{
    AiParams_140458150* pParams;            // 0x00
    char pad08[8];
    Unit* pTarget;                          // 0x10
    char pad18[0x10];
    MonStats_140458150* pMonStats;          // 0x28
};

void sub_00000001403F5EB0(Game* pGame, Unit* pUnit, AiParams_140458150* pParams, int nParam);   // 0x00000001403F5EB0
// iblis: differs this unit declares it on its own view of the same types
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
struct Unit_1402EB5B0;
struct Game_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit);   // 0x00000001402EB5B0
void sub_000000014044ECE0(Game* pGame, Unit* pUnit);   // 0x000000014044ECE0
void EVENT_SetEvent(Game* game, Unit* unit, int type, unsigned int frame, int param, int extra, int flags);   // 0x00000001402EC310

__forceinline void UpdatePets_140458150(Game* pGame, Unit* pUnit)
{
    if (pUnit)
    {
        for (Pet_140458150* pPet = pUnit->pPets; pPet; )
        {
            Pet_140458150* pNext = pPet->pNext;
            if (pPet->nType == 2)
                sub_00000001402EB5B0((Game_1402EB5B0*)pGame, (Unit_1402EB5B0*)pPet);
            pPet = pNext;
        }
    }
}

// Monster AI step: outside AI types 10 and 11, a monster with a skill uses it on the target once it has taken two
// steps; otherwise runs the shared step, updates its type-2 pets and schedules the next AI event.
// 0x0000000140458150
void sub_0000000140458150(Game* pGame, Unit* pUnit, Args_140458150* pArgs)
{
    AiParams_140458150* pParams = pArgs->pParams;
    if ((unsigned)(pParams->nType - 10) > 1)
    {
        MonStats_140458150* pMonStats = pArgs->pMonStats;
        short nSkill = pMonStats->nSkill;
        if (nSkill >= 0 && pParams->nSteps >= 2)
        {
            UseSkill(pGame, pUnit, pMonStats->nSkillMode, nSkill, pArgs->pTarget, 0, 0, 0);
            pParams->nSteps = 1;
            sub_000000014044ECE0(pGame, pUnit);
            return;
        }
        sub_00000001403F5EB0(pGame, pUnit, pParams, pParams->nType);
        UpdatePets_140458150(pGame, pUnit);
    }
    else
    {
        sub_00000001403F5EB0(pGame, pUnit, pParams, pParams->nType);
        UpdatePets_140458150(pGame, pUnit);
    }
    EVENT_SetEvent(pGame, pUnit, 2, pGame->nFrame + 1, 0, 0, 0);
}
