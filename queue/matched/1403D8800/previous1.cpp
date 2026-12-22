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

// 0x1403D8800
void sub_00000001403D8800(Game* game, Unit* unit)
{
    sub_0000000140336780(game, unit, 2, game->frame + 1, 0, 0, 0);
}
