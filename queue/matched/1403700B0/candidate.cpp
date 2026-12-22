struct Seed {
    unsigned int low;
    unsigned int high;
};
struct ObjectControl {
    Seed seed;
};
struct Game {
    unsigned char reserved[8656];
    ObjectControl* objects;
};
struct Unit;
struct Event {
    Game* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

// 0x1403700B0
void sub_00000001403700B0(Event* event)
{
    Seed& seed = event->game->objects->seed;
    unsigned __int64 value = seed.low * 1791398085ULL + seed.high;
    seed.low = static_cast<unsigned int>(value);
    seed.high = static_cast<unsigned int>(value >> 32);
    if (value & 1)
        UNITS_ChangeAnimMode(event->unit, 1);
}
