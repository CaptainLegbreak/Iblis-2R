struct D2QuestDataStrc {
    unsigned char reserved[20];
    unsigned char state;
    unsigned char padding[90];
    unsigned char completed;
};
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*); // 0x140424DE0

// 0x140425610
void ACT1Q4_Callback06_ResetInifussTree(D2QuestDataStrc* quest)
{
    if (quest->completed != 1 && quest->state <= 5) {
        QUESTS_StateDebug(quest, 3);
        ACT1Q4_ResetInifussTree(quest);
    }
}
