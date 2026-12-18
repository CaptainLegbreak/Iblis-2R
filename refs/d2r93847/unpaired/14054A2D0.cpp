// Adapted from Iblis-Codex ACT5Q3_RemoveTownNpcs (1.14d, Source/D2Game/Quests/a5q3.cpp) and D2MOO (MIT). D2R closes
// Drehya's NPC windows (0x140545800) unconditionally before the death mode.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2MonsterModeEvent
{
    void* _unk0x00[2];
    D2UnitStrc* pOwner;                              // +0x10
    void* _unk0x18[3];
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x94];
    int nDrehyaState;                                // +0xA4
    int bNihlathakLeftTown;                          // +0xA8
    char _unk0x0AC[0x5];
    unsigned char bDrehyaMonsterInTownSpawned;       // +0xB1
    char _unk0x0B2[0x1];
    unsigned char bNihlathakMonsterInTownSpawned;    // +0xB3
    int nDrehyaMonsterInTownGUID;                    // +0xB4
    char _unk0x0B8[0x4];
    int nNihlathakMonsterInTownGUID;                 // +0xBC
    char _unk0x0C0[0x7C];
    int nNihlathakObjectInTownGUID;                  // +0x13C
};

void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
void sub_0000000140348B00(D2UnitStrc* pUnit);   // 0x0000000140348B00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void SUNITINACTIVE_DeleteSingleListNode(D2GameStrc* pGame, short nUnitType, short nClassId, char nArg);   // 0x00000001405040D0
// iblis: differs the caller passes the last argument as a byte (mov r9b, 4); 0x1405E3280 declares it int
void sub_0000000140545800(D2UnitStrc* pNpc, bool bAdjacent);   // 0x0000000140545800
void sub_000000014054A760(D2QuestDataStrc* pQuestData, D2UnitStrc* pNihlathak);   // 0x000000014054A760

// 0x000000014054A2D0
void ACT5Q3_RemoveTownNpcs(D2QuestDataStrc* pQuestData)
{
    if (pQuestData->bDrehyaMonsterInTownSpawned && pQuestData->nDrehyaState != 2)
    {
        D2UnitStrc* pDrehya = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestData->nDrehyaMonsterInTownGUID);
        if (pDrehya)
        {
            sub_0000000140545800(pDrehya, true);

            D2MonsterModeEvent tModeChange;
            sub_00000001404471E0_InitModeEvent(pDrehya, 12, &tModeChange);
            sub_00000001404475C0_SetMode(pQuestData->pGame, &tModeChange, 1);

            const int nDrehyaGUID = pQuestData->nDrehyaMonsterInTownGUID;
            const int nUnitType = UNITS_GetUnitType(pDrehya);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pDrehya);
            sub_00000001402EF4D0(pRoom, nUnitType, nDrehyaGUID);
            sub_0000000140348B00(pDrehya);
            UNITROOM_RemoveUnitFromRoom(pDrehya);
        }
        else
        {
            SUNITINACTIVE_DeleteSingleListNode(pQuestData->pGame, 1, 0x200, 4);
        }

        pQuestData->bDrehyaMonsterInTownSpawned = 0;
    }

    if (pQuestData->bNihlathakMonsterInTownSpawned)
    {
        D2UnitStrc* pNihlathak = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestData->nNihlathakMonsterInTownGUID);
        if (pNihlathak)
        {
            sub_000000014054A760(pQuestData, pNihlathak);

            D2UnitStrc* pNihlathakInTown = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestData->nNihlathakObjectInTownGUID);
            if (pNihlathakInTown)
            {
                D2GameStrc* pGame = pQuestData->pGame;
                EVENT_SetEvent(pGame, pNihlathakInTown, 7, pGame->dwGameFrame + 1, 0, 0, 0);
            }
        }
        else
        {
            SUNITINACTIVE_DeleteSingleListNode(pQuestData->pGame, 1, 0x202, 4);
        }

        pQuestData->bNihlathakMonsterInTownSpawned = 0;
    }

    if (!pQuestData->bNihlathakLeftTown)
    {
        pQuestData->bNihlathakLeftTown = 1;
    }
}
