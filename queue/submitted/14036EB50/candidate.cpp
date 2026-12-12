struct Unit;
struct Level {
    unsigned char reserved[504];
    int id;
};
struct Room {
    unsigned char reserved[144];
    Level* level;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[24];
    Room* data;
};

struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Event {
    Game* game;
    Unit* unit;
    D2ActiveRoomStrc* room;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14036EB50
void sub_000000014036EB50(Event* event)
{
    if (event->room && event->room->data->level->id == 1) {
        Game* game = event->game;
        sub_0000000140336310(game, event->unit, 8, game->frame + 60, nullptr, 0, 0, 0);
    } else {
        sub_000000014027F320(event->unit, 2);
        Game* game = event->game;
        sub_0000000140336310(game, event->unit, 0, game->frame + 25, nullptr, 0, 0, 0);
    }
}
