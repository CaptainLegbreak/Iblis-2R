// 0x0000000140549890  Source/D2Game/Quests/a5q5.cpp
// Based on Iblis-Codex ACT5Q5_OnPlayerDied (Source/D2Game/QUESTS/a5q5.cpp): when a player dies on the Arreat Summit
// while the Ancients can be fought and no portal is open, the living players on the summit are counted; with none
// left the Ancients are reset. In D2R the quest's extra data sits inside the quest object at +0x20.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0xB];
    int nActivePortalCount;                          // +0x0C
    unsigned char active;                            // +0x10
    unsigned char bActivatable;                      // +0x11
    char _unk0x12[0x42];
    int nLivingPlayersOnSummit;                      // +0x54
};

struct D2QuestDataStrc
{
    char _unk0x00[0x11];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
};

typedef int (*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_000000014054E870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054E870
// iblis: differs an iterate callback: SUNIT_IterateUnitsOfType passes (game, unit, arg); the verified body ignores the arg
void sub_0000000140550A60(D2GameStrc* pGame, D2QuestDataStrc* pQuestData, D2Act5Quest5Strc* pQuestDataEx);   // 0x0000000140550A60

// 0x0000000140549890
void ACT5Q5_OnPlayerDied(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_GetLevelIdFromRoom(pRoom) != 120)
    {
        return;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x23);
    if (!pQuestData || !pQuestData->bNotIntro)
    {
        return;
    }

    D2Act5Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->nActivePortalCount || pQuestDataEx->bAncientsDefeated || !pQuestDataEx->bActivatable)
    {
        return;
    }

    pQuestDataEx->nLivingPlayersOnSummit = 0;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_000000014054E870);

    if (!pQuestDataEx->nLivingPlayersOnSummit)
    {
        pQuestData->tQuestDataEx.bActivatable = 0;
        pQuestData->tQuestDataEx.active = 0;
        sub_0000000140550A60(pGame, pQuestData, &pQuestData->tQuestDataEx);
    }
}
