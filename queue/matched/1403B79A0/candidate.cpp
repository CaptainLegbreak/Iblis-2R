struct Quest {
    unsigned char reserved[17];
    bool active;
};
struct QuestEvent {
    unsigned char reserved[40];
    int oldLevel;
    int unused;
    int newLevel;
};
struct Event;
void sub_000000014031FB10(Quest* quest, Event* event);   // 0x000000014031FB10

// 0x1403B79A0
void sub_00000001403B79A0(Quest* quest, QuestEvent* event)
{
    if (quest->active && event->newLevel >= 40 && event->oldLevel == 40)
        sub_000000014031FB10(quest, (Event*)event);
}
