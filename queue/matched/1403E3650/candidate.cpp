struct Game;
struct Unit {
    unsigned char reserved[296];
    unsigned int secondaryFlags;
};
int sub_0000000140378850(Game* game, Unit* unit);   // 0x0000000140378850
void sub_000000014027F7E0(Unit*, float); // 0x14027F7E0
void sub_0000000140378920(Game*, Unit*, int); // 0x140378920

// 0x1403E3650
int sub_00000001403E3650(Game* game, Unit* unit)
{
    sub_0000000140378850(game, unit);
    sub_000000014027F7E0(unit, 1.0f);
    if (unit && (unit->secondaryFlags & 0x08000000))
        sub_0000000140378920(game, unit, 11);
    return 1;
}
