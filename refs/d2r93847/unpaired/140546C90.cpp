// Source/D2Game/Quests/a5q6.cpp
// From Iblis-Codex's ACT5Q6_IsWorldStoneChamberClosed (1.14d).

struct D2GameStrc;
struct D2UnitStrc;

struct D2Act5Quest6Strc
{
    char _unk0x00[0x86];
    unsigned char bWorldStoneChamberOpen;            // +0x86
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act5Quest6Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x0000000140546C90
int ACT5Q6_IsWorldStoneChamberClosed(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x24);
    if (pQuestData && pQuestData->tQuestDataEx.bWorldStoneChamberOpen == 1)
    {
        return 0;
    }

    return 1;
}
