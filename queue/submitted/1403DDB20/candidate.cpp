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

// 0x1403DDB20
void sub_00000001403DDB20(Game* game, Unit* unit, int param, int force)
{
    if (!force && param == 18)
        return;
    if (unit && unit->mode != 0)
        return;
    EVENT_SetEvent(game, unit, 7, game->frame + 4, param, 0, 0);
}
