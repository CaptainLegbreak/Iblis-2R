// Source/D2Game/Quests/a5q5.cpp
// From Iblis-Codex's ACT5Q5_IsArreatSummitClosed (1.14d): the summit stays closed while the quest is started and
// the Ancients are not defeated.

struct D2GameStrc;
struct D2UnitStrc;

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x0000000140546B20
int ACT5Q5_IsArreatSummitClosed(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTargetLevel)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x23);
    if (pQuestData->bNotIntro && !pQuestData->tQuestDataEx.bAncientsDefeated)
    {
        return 1;
    }

    return 0;
}
