struct Game;
struct Unit {
    unsigned char reserved[296];
    unsigned int secondaryFlags;
};
int sub_0000000140378850(Game*, Unit*); // 0x140378850
void sub_000000014027F7E0(Unit*, float); // 0x14027F7E0
void sub_00000001403E41E0(Game*, Unit*); // 0x1403E41E0

// 0x1403E4430
int sub_00000001403E4430(Game* game, Unit* unit)
{
    sub_0000000140378850(game, unit);
    sub_000000014027F7E0(unit, 1.0f);
    if (unit && (unit->secondaryFlags & 0x08000000)) {
        sub_00000001403E41E0(game, unit);
        return 2;
    }
    return 1;
}
