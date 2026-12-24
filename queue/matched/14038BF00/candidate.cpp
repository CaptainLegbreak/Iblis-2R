struct Game;
struct Unit {
    unsigned char reserved[292];
    unsigned int flags;
};
struct ModeChange {
    unsigned char reserved[8];
    Unit* unit;
};
void sub_000000014032D230(Game*, Unit*, int); // 0x14032D230
int sub_0000000140366920(Game*, Unit*); // 0x140366920

// 0x14038BF00
int sub_000000014038BF00(Game* game, ModeChange* change)
{
    Unit* unit = change->unit;
    sub_000000014032D230(game, unit, 14);
    if (unit)
        unit->flags &= ~0x40u;
    return sub_0000000140366920(game, unit);
}
