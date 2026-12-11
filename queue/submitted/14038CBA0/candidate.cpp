struct Game;
struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
    Unit* player;
};
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[136];
    unsigned char pending;
};
void VisitPlayer(); // 0x14038C0C0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14038CBA0
bool sub_000000014038CBA0(Game* game, Quest* quest)
{
    if (quest->lastState != 4) {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    quest->pending = 0;
    return true;
}
