struct D2GameStrc;
struct D2QuestDataStrc;

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
int sub_000000014059E9D0(D2QuestDataStrc* pQuestData);   // 0x000000014059E9D0

// 0x000000014059F020
int sub_000000014059F020(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (pQuestData)
    {
        return sub_000000014059E9D0(pQuestData);
    }

    return 0x133;
}
