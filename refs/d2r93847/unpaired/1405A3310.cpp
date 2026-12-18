// When the player has no 'box ' quest item, counts it in quest 9's data (+0x34). Written from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x34];
    int n34;                                         // +0x34
};

D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405A3310
int sub_00000001405A3310(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    if (!ITEMS_FindQuestItem(pGame, pPlayer, ' xob'))
    {
        D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 9);
        if (pQuest)
            ++pQuest->n34;
    }

    return 0;
}
