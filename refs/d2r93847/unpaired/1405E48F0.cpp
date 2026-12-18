// The byte at +0x33 of quest 23's data, or 0 when the game has none.

struct D2GameStrc;
struct D2QuestDataStrc;

struct sub_00000001405E48F0_Quest23Data
{
    char _unk0x00[0x33];
    unsigned char nValue;                            // +0x33
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405E48F0
unsigned char sub_00000001405E48F0(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 23);
    if (pQuestData)
    {
        return ((sub_00000001405E48F0_Quest23Data*)pQuestData)->nValue;
    }

    return 0;
}
