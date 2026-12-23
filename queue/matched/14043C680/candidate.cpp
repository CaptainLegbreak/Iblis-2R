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
void sub_000000014036AF00(Quest* quest, Event* event);   // 0x000000014036AF00

// 0x14043C680
void sub_000000014043C680(Quest* quest, QuestEvent* event)
{
    if (event->oldLevel == 75)
        sub_000000014036AF00(quest, (Event*)event);
}
