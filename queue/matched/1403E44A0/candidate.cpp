struct Game;
struct Unit {
    unsigned char reserved[292];
    unsigned int flags;
};
struct ModeChange {
    unsigned char reserved[8];
    Unit* unit;
};
void sub_0000000140378920(Game*, Unit*, int); // 0x140378920
int sub_00000001403B2650(Game*, Unit*); // 0x1403B2650

// 0x1403E44A0
int sub_00000001403E44A0(Game* game, ModeChange* change)
{
    Unit* unit = change->unit;
    sub_0000000140378920(game, unit, 14);
    if (unit)
        unit->flags &= ~0x40u;
    return sub_00000001403B2650(game, unit);
}
