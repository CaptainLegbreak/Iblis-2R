struct Game;
struct Unit {
    int type;
    int classId;
    int id;
};
struct PlayerList {
    int playerIds[32];
    unsigned short playerCount;
};
struct Quest {
    unsigned char reserved[56];
    PlayerList players;
};
struct Event {
    unsigned char reserved[24];
    Unit* player;
};
void sub_000000014031FE00(); // 0x14031FE00

// 0x1403B3870
void sub_00000001403B3870(Quest* quest, Event* event)
{
    sub_000000014031FE00();
    int id = !event->player ? -1 : event->player->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    int i = 0;
    if (count) {
        int* player = list->playerIds;
        do {
            if (*player == id) {
                if (i != list->playerCount - 1)
                    list->playerIds[i] = list->playerIds[list->playerCount - 1];
                --list->playerCount;
                break;
            }
            ++i;
            ++player;
        } while (i < count);
    }
}
