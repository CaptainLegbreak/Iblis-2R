// Source/D2Game/Quests/a2q4.cpp
// From Iblis-Codex's ACT2Q4_IsHaremBlockerObjectOpened (1.14d).

struct D2GameStrc;

struct D2Act2Quest4Strc
{
    char _unk0x00[0x44];
    unsigned short nHaremBlockerObjectMode;          // +0x44
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x000000014059EFF0
int ACT2Q4_IsHaremBlockerObjectOpened(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (pQuestData && pQuestData->tQuestDataEx.nHaremBlockerObjectMode == 2)
    {
        return 1;
    }

    return 0;
}
