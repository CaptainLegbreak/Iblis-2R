struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int); // 0x1402EC310

// 0x1403DC0D0
void sub_00000001403DC0D0(Game* game, Unit* unit)
{
    EVENT_SetEvent(game, unit, 2, game->frame + 1, 0, 0, 0);
}
