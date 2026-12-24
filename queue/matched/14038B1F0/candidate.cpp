struct Game;
struct Unit {
    unsigned char reserved[296];
    unsigned int secondaryFlags;
};
int sub_000000014032D160(Game* game, Unit* unit);   // 0x000000014032D160
void sub_0000000140238840(Unit*, float); // 0x140238840
void sub_000000014032D230(Game*, Unit*, int); // 0x14032D230

// 0x14038B1F0
int sub_000000014038B1F0(Game* game, Unit* unit)
{
    sub_000000014032D160(game, unit);
    sub_0000000140238840(unit, 1.0f);
    if (unit && (unit->secondaryFlags & 0x08000000))
        sub_000000014032D230(game, unit, 11);
    return 1;
}
