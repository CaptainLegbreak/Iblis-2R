struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x2C];
    unsigned char n2C;                               // +0x2C
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405E9890
bool sub_00000001405E9890(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    if (pQuestData)
    {
        return pQuestData->n2C == 0;
    }

    return true;
}
