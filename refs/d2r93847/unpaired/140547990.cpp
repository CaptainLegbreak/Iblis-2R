// Source/D2Game/Quests/a5q3.cpp
// From Iblis-Codex's ACT5Q3_IsDrehyaNotRescued (1.14d), in D2R's single-condition form.

struct D2GameStrc;

struct D2Act5Quest3Strc
{
    char _unk0x00[0x84];
    int nDrehyaState;                                // +0x84
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act5Quest3Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x0000000140547990
int ACT5Q3_IsDrehyaNotRescued(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x21);
    if (pQuestData && pQuestData->tQuestDataEx.nDrehyaState == 0)
    {
        return 1;
    }

    return 0;
}
