// When the player carries the quest item 'bbb ' (ITEMS_FindQuestItem), sets the flag at +0x24 of quest 15's data.
// Written from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x24];
    bool bFlag24;                                    // +0x24
};

D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x00000001405EC1F0
void sub_00000001405EC1F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    if (ITEMS_FindQuestItem(pGame, pPlayer, ' bbb'))
        QUESTS_GetQuestData(pGame, 15)->bFlag24 = true;
}
