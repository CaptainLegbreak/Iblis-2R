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
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
void sub_000000014038D3D0(Game*, Unit*); // 0x14038D3D0
void Event(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x14038D4C0
void sub_000000014038D4C0(Game* game, Unit* unit)
{
    if (unit && unit->mode == 1)
        UNITS_ChangeAnimMode(unit, 2);
    UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(unit));
    Seed* seed = game->seed;
    sub_000000014038D3D0(game, unit);
    unsigned long long next = 1791398085ULL * seed->low + seed->high;
    seed->low = static_cast<unsigned int>(next);
    seed->high = static_cast<unsigned int>(next >> 32);
    Event(game, unit, 0, game->frame + 15 + seed->low % 35, nullptr, 0, 0, 0);
}
