struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char unknown;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[3];
    bool ready;
    unsigned char extra[27];
    int itemCount;
    bool done;
};
struct Unit;
struct Event {
    void* reserved[2];
    Unit* item;
};
int GetItemCode(Unit*); // 0x1402275A0

// 0x1403EFEB0
void sub_00000001403EFEB0(Quest* quest, Event* event)
{
    if (GetItemCode(event->item) == 540226407 && !--quest->itemCount &&
        quest->ready && quest->active && quest->stage < 5)
        quest->done = true;
}
