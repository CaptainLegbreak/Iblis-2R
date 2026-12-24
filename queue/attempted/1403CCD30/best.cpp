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
int GetItemCode(Unit*); // 0x1402275A0
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x000000014031BB80
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*); // 0x1403CCBD0

// 0x1403CCD30
void sub_00000001403CCD30(D2QuestDataStrc* quest, Event* event)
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
