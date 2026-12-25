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

// 0x1403DDAE0
void sub_00000001403DDAE0(Game* game, Unit* unit, int param, int force)
{
    if (!force || !unit || unit->mode != 3)
        return;
    EVENT_SetEvent(game, unit, 7, game->frame + 2, param, 0, 0);
}
