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
void sub_0000000140238380(Unit*, int); // 0x140238380
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x140323700
void sub_0000000140323700(Event* event)
{
    if (event->room && event->room->data->level->id == 1) {
        Game* game = event->game;
        sub_00000001402EC000(game, event->unit, 8, game->frame + 60, nullptr, 0, 0, 0);
    } else {
        sub_0000000140238380(event->unit, 2);
        Game* game = event->game;
        sub_00000001402EC000(game, event->unit, 0, game->frame + 25, nullptr, 0, 0, 0);
    }
}
