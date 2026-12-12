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
void sub_000000014036B1F0(); // 0x14036B1F0

// 0x14040C000
void sub_000000014040C000(Quest* quest, Event* event)
{
    sub_000000014036B1F0();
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
