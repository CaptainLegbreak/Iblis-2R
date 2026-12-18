// a3q5.cpp: whether quest 18's flag at +0x20 is set.

struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    unsigned char nField20;                          // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405E9C50
int sub_00000001405E9C50(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 18);
    return pQuestData && pQuestData->nField20;
}
