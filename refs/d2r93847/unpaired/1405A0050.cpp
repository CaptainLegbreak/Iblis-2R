// Quest 11: when its data exists with state 1 at +0x33 and the flag at +0x34 clear, sets the flag and returns 1.
// Written from the disassembly.

struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x33];
    unsigned char n33;                               // +0x33
    unsigned char n34;                               // +0x34
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405A0050
int sub_00000001405A0050(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 11);
    if (pQuest && pQuest->n33 == 1 && !pQuest->n34)
    {
        pQuest->n34 = 1;
        return 1;
    }

    return 0;
}
