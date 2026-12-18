// D2Game quests: clears the byte at +0x20 of quest 0x12's data, when there is one.

struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    unsigned char nField20;                          // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405EB350
void sub_00000001405EB350(D2GameStrc* pGame)
{
    if (D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 0x12))
    {
        pQuestData->nField20 = 0;
    }
}
