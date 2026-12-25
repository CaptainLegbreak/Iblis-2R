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

// 0x1403DDB70
void sub_00000001403DDB70(Game* game, Unit* unit, int param)
{
    if (unit && unit->mode != 0)
        return;
    EVENT_SetEvent(game, unit, 7, game->frame + 75, param, 0, 0);
}
