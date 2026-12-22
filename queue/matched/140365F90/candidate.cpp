struct D2TextHeaderStrc;
struct QuestDialogEntry {
    unsigned short npcId;
    unsigned short stringId;
    int menu;
};
struct QuestDialogChain {
    QuestDialogEntry entries[16];
    int count;
};
struct D2QuestDataStrc {
    unsigned char reserved[744];
    QuestDialogChain* dialogChains;
};
void TEXT_AddNodeToTextList(D2TextHeaderStrc*, unsigned short, int); // 0x1402E0910

// 0x140365F90
void QUESTS_InitScrollTextChain(D2QuestDataStrc* quest, D2TextHeaderStrc* text,
                                unsigned short npcId, int startIndex)
{
    QuestDialogChain* chain = &quest->dialogChains[startIndex];
    for (int i = 0; i < chain->count; ++i) {
        QuestDialogEntry* entry = &chain->entries[i];
        if (entry->npcId == npcId)
            TEXT_AddNodeToTextList(text, entry->stringId, entry->menu == 1 ? 0 : entry->menu);
    }
}
