struct Game;
struct Unit {
    unsigned char reserved[296];
    unsigned int secondaryFlags;
};
int sub_000000014032D160(Game*, Unit*); // 0x14032D160
void sub_0000000140238840(Unit*, float); // 0x140238840
void sub_000000014038BC40(Game*, Unit*); // 0x14038BC40

// 0x14038BE90
int sub_000000014038BE90(Game* game, Unit* unit)
{
    sub_000000014032D160(game, unit);
    sub_0000000140238840(unit, 1.0f);
    if (unit && (unit->secondaryFlags & 0x08000000)) {
        sub_000000014038BC40(game, unit);
        return 2;
    }
    return 1;
}
