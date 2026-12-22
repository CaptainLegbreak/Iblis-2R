struct Seed {
    unsigned int low;
    unsigned int high;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
    unsigned char padding[8284];
    Seed* seed;
};
struct Unit {
    unsigned char reserved[12];
    int mode;
};
struct D2ActiveRoomStrc;
struct D2UnitStrc;
void sub_000000014027F320(Unit*, int); // 0x14027F320
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
void sub_00000001403E5970(Game*, Unit*); // 0x1403E5970
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x1403E5A60
void sub_00000001403E5A60(Game* game, Unit* unit)
{
    if (unit && unit->mode == 1)
        sub_000000014027F320(unit, 2);
    UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(unit));
    Seed* seed = game->seed;
    sub_00000001403E5970(game, unit);
    unsigned long long next = 1791398085ULL * seed->low + seed->high;
    seed->low = static_cast<unsigned int>(next);
    seed->high = static_cast<unsigned int>(next >> 32);
    sub_0000000140336310(game, unit, 0, game->frame + 15 + seed->low % 35, nullptr, 0, 0, 0);
}
