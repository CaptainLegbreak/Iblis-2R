struct Game;
struct D2QuestDataStrc {
    void* callbacks;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char unknown;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
};
struct Event {
    unsigned char reserved[48];
    int newLevel;
};
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

// 0x1404390F0
void sub_00000001404390F0(D2QuestDataStrc* quest, Event* event)
{
    if (event->newLevel == 77 && quest->active && quest->stage < 3)
        QUESTS_StateDebug(quest, 1);
}
