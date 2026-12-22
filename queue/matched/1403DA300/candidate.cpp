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
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int); // 0x140336780

// 0x1403DA300
void sub_00000001403DA300(Game* game, Unit* unit, unsigned char param)
{
    if (unit && unit->mode != 0)
        return;
    EVENT_SetEvent(game, unit, 7, game->frame + 75, param, 0, 0);
}
