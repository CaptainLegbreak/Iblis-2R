// 0x00000001405490F0  Source/D2Game/Quests/a5q3.cpp
// Based on Iblis-Codex ACT5Q3_OnDrehyaRescued (1.14d 0x0058A980, Source/D2Game/Quests/a5q3.cpp). In D2R the quest's
// extra data sits inside the quest object at +0x20 instead of behind a pointer.
struct D2GameStrc;
struct D2UnitStrc;

struct D2Act5Quest3Strc
{
    char _unk0x00[0x84];
    int nDrehyaState;                                // +0x84
    char _unk0x88[0x25];
    unsigned char bChangeToSpecialObjectModeOutsideTown;   // +0xAD
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act5Quest3Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void ACT5Q3_SpawnDrehyaInTown(D2QuestDataStrc* pQuestData, D2Act5Quest3Strc* pQuestDataEx);   // 0x000000014054A480

// 0x00000001405490F0
void ACT5Q3_OnDrehyaRescued(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x21);
    if (!pQuestData)
    {
        return;
    }

    D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bChangeToSpecialObjectModeOutsideTown = 1;
    pQuestDataEx->nDrehyaState = 2;
    ACT5Q3_SpawnDrehyaInTown(pQuestData, pQuestDataEx);
}
