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
    unsigned char reserved[488];
    PlayerList players;
};
struct Event {
    unsigned char reserved[24];
    Unit* player;
};

// 0x14033B150
void sub_000000014033B150(Quest* quest, Event* event)
{
    int id = !event->player ? -1 : event->player->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}
