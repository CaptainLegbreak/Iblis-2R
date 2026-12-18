// Sets the flag at +0xBA of quest 4's data, when the game has it.

struct D2GameStrc;
struct D2QuestDataStrc;

struct sub_00000001405DBC60_Quest4Data
{
    char _unk0x00[0xBA];
    unsigned char bFlag;                             // +0xBA
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405DBC60
void sub_00000001405DBC60(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (pQuestData)
    {
        ((sub_00000001405DBC60_Quest4Data*)pQuestData)->bFlag = 1;
    }
}
