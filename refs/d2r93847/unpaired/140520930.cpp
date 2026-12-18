// Death Mark's server-side pet callback.
// Classic interfaces cross-checked against ThePhrozenKeep/D2MOO (MIT).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2SkillsTxt
{
    char pad0[0x13c];
    short nPetTeleportOverlay;
};

struct D2DeathMarkPetArgs
{
    int nAIParam;
    int nAIValue;
    int nX;
    int nY;
    int nPetsRemaining;
    bool bClearAilments;
    const D2SkillsTxt* pSkillsTxt;
};

void UNITS_SetOverlay(D2UnitStrc*, int, int);  // 0x0000000140349020
void sub_000000014044DDC0(D2GameStrc*, D2UnitStrc*);  // 0x000000014044DDC0
void sub_000000014044DE30(D2GameStrc*, D2UnitStrc*);  // 0x000000014044DE30
void sub_000000014044DEA0(D2GameStrc*, D2UnitStrc*);  // 0x000000014044DEA0
int SUNIT_TeleportUnit(D2GameStrc*, D2UnitStrc*, D2ActiveRoomStrc*, int, int, int, int);  // 0x0000000140491CA0
void AITACTICS_Idle(D2GameStrc*, D2UnitStrc*, int);  // 0x00000001404A6D10
void sub_00000001405459A0(D2UnitStrc*, int, int);  // 0x00000001405459A0

// 0x0000000140520930
void sub_0000000140520930(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pPet, D2DeathMarkPetArgs* pArgs)
{
    if (!pPet)
        return;

    if (!pArgs || pArgs->nPetsRemaining <= 0)
        return;

    if (!SUNIT_TeleportUnit(pGame, pPet, nullptr, pArgs->nX, pArgs->nY, 0, 0))
        return;

    UNITS_SetOverlay(pPet, pArgs->pSkillsTxt->nPetTeleportOverlay, 0);
    if (pArgs->nAIParam)
        sub_00000001405459A0(pPet, pArgs->nAIParam, pArgs->nAIValue);

    AITACTICS_Idle(pGame, pPet, 1);
    if (pArgs->bClearAilments)
    {
        sub_000000014044DEA0(pGame, pPet);
        sub_000000014044DE30(pGame, pPet);
        sub_000000014044DDC0(pGame, pPet);
    }

    --pArgs->nPetsRemaining;
}

