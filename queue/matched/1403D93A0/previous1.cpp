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
void sub_0000000140336780(Game*, Unit*, int, unsigned int, int, int, int); // 0x140336780

// 0x1403D93A0
void sub_00000001403D93A0(Game* game, Unit* unit, unsigned char param)
{
    if (unit && unit->mode != 3 && unit->mode != 0)
        return;
    sub_0000000140336780(game, unit, 7, game->frame + 2, param, 0, 0);
}
