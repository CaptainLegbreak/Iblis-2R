struct Unit;
struct Seed {
    unsigned int low;
    unsigned int high;
};
struct ObjectControl {
    Seed seed;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
    unsigned char reserved2[8656 - 372];
    ObjectControl* objects;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x0000000140336310

inline unsigned int SEED_RollRandomNumber(Seed* pSeed)
{
    unsigned __int64 value = pSeed->low * 1791398085ULL + pSeed->high;
    pSeed->low = static_cast<unsigned int>(value);
    pSeed->high = static_cast<unsigned int>(value >> 32);
    return static_cast<unsigned int>(value);
}

inline int SEED_RollLimitedRandomNumber(Seed* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Schedules event 8 for the unit a random 25 to 274 frames from now.
// 0x000000014036F660
void sub_000000014036F660(Event* event)
{
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 8, game->frame + 25 + SEED_RollLimitedRandomNumber(&event->game->objects->seed, 250), nullptr, 0, 0, 0);
}
