// Removes the three Ancients and resets their statues and the altar. Shape from Iblis-Codex's
// ACT5Q5_DeactivateAncientMonsters (a5q5.cpp), with ACT5Q5_RemoveAncientMonster inlined; offsets from D2R.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc;

struct D2QuestDataStrc
{
    void* _unk0x00;
    D2GameStrc* pGame;                               // +0x08
};

struct D2Act5Quest5Strc
{
    char _unk0x00[0x14];
    int nAncientStatueGUID[3];                       // +0x14
    int nAncientMonsterGUID[3];                      // +0x20
    unsigned char bAncientMonsterSpawned[3];         // +0x2C
    char _unk0x2F[0x1];
    int nAncientStatueObjectMode[3];                 // +0x30
    unsigned char bAncienStatueRespawned[3];         // +0x3C
    char _unk0x3F[0x1];
    int nAncientsSpawned;                            // +0x40
    int nAncientsAlive;                              // +0x44
    unsigned char bAncientsActivated;                // +0x48
    char _unk0x49[0x3];
    int nAltarObjectMode;                            // +0x4C
    int nAltarGUID;                                  // +0x50
};

struct D2MonsterModeEvent
{
    void* _unk0x00[2];
    D2UnitStrc* pOwner;                              // +0x10
    void* _unk0x18[3];
};

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void SUNITINACTIVE_DeleteSingleListNode(D2GameStrc* pGame, short nUnitType, short nClassId, char nArg);   // 0x00000001405040D0
// iblis: differs the caller passes the last argument as a byte (mov r9b, 4); 0x1405E3280 declares it int
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014048E820
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent);   // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue);   // 0x00000001404475C0
void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
void sub_0000000140348B00(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0

static __forceinline bool ACT5Q5_RemoveAncientMonster(D2GameStrc* pGame, int nAncientMonsterGUID)
{
    D2UnitStrc* pAncientMonster = SUNIT_GetServerUnit(pGame, 1, nAncientMonsterGUID);
    if (!pAncientMonster)
    {
        return false;
    }

    if (STATES_CheckState(pAncientMonster, 54))
    {
        SUNIT_SetUninterruptable(pAncientMonster, 0);
    }

    if (UNITS_GetRoom(pAncientMonster))
    {
        D2MonsterModeEvent tModeChange;
        sub_00000001404471E0_InitModeEvent(pAncientMonster, 12, &tModeChange);
        sub_00000001404475C0_SetMode(pGame, &tModeChange, 1);
        sub_00000001402EF4D0(UNITS_GetRoom(pAncientMonster), 1, nAncientMonsterGUID);
        sub_0000000140348B00(pAncientMonster);
        UNITROOM_RemoveUnitFromRoom(pAncientMonster);
    }

    return true;
}

// 0x0000000140550A60
void ACT5Q5_DeactivateAncientMonsters(D2GameStrc* pGame, D2QuestDataStrc* pQuestData, D2Act5Quest5Strc* pQuestDataEx)
{
    for (int i = 0; i < 3; ++i)
    {
        if (pQuestDataEx->bAncientMonsterSpawned[i])
        {
            if (ACT5Q5_RemoveAncientMonster(pGame, pQuestDataEx->nAncientMonsterGUID[i]))
            {
                --pQuestDataEx->nAncientsSpawned;
                --pQuestDataEx->nAncientsAlive;
            }
            else
            {
                SUNITINACTIVE_DeleteSingleListNode(pGame, 1, i + 0x21C, 4);
            }

            pQuestDataEx->bAncientMonsterSpawned[i] = 0;
        }
    }

    pQuestDataEx->bAncientsActivated = 0;

    for (unsigned int i = 0; i < 3; ++i)
    {
        pQuestDataEx->bAncienStatueRespawned[i] = 0;
        D2UnitStrc* pAncientStatue = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nAncientStatueGUID[i]);
        if (pAncientStatue)
        {
            UNITS_ChangeAnimMode(pAncientStatue, 0);
        }
        pQuestDataEx->nAncientStatueObjectMode[i] = 0;
    }

    pQuestDataEx->nAltarObjectMode = 0;
    D2UnitStrc* pAltar = SUNIT_GetServerUnit(pGame, 2, pQuestDataEx->nAltarGUID);
    if (pAltar)
    {
        UNITS_ChangeAnimMode(pAltar, 0);
    }
}
