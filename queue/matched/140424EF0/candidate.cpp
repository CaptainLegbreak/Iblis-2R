extern "C" int memcmp(const void*, const void*, unsigned __int64);
struct Unit;
struct Event {
    void* reserved[2];
    Unit* item;
};
struct D2QuestDataStrc {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
    unsigned char data[82];
    unsigned char ready;
    unsigned char padding2[7];
    unsigned char completed;
    unsigned char padding3[52];
    int itemCount;
};
int GetItemCode(Unit*); // 0x14026E470
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*); // 0x140424DE0

// 0x140424EF0
void sub_0000000140424EF0(D2QuestDataStrc* quest, Event* event)
{
    if (!quest->active || quest->state == 6)
        return;
    int code = GetItemCode(event->item);
    if (code == 543452002 || code == 544435042)
        --quest->itemCount;
    const int empty = 0;
    if (memcmp(&quest->itemCount, &empty, sizeof(empty)) == 0 &&
        quest->state <= 5 && quest->completed != 1 && quest->ready == 1) {
        QUESTS_StateDebug(quest, 3);
        ACT1Q4_ResetInifussTree(quest);
    }
}
