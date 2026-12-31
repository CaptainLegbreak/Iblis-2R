#include <cstring>
#include "D2Assert.h"
struct Seed_1ABF70
{
    unsigned int low, high;
};
struct Unit
{
    char pad0[0x28];
    Seed_1ABF70 pSeed;
};
Unit* sub_000000014006B290(unsigned int);       // 0x000000014006B290
extern int g_PlayerIndex;         // 0x0000000141DD2314
extern Seed_1ABF70 g_0000000141E7D628; // 0x0000000141E7D628
// iblis: differs the same two words, as low and high half of the pSeed
template <class T> T __cdecl common_time(T* const);
// Seeds the client from the time on first use.
struct Initialize_1ABF70
{
    Initialize_1ABF70()
    {
        g_0000000141E7D628.low = (unsigned)common_time<long long>(nullptr);
        memset(&g_0000000141E7D628.high, 0, sizeof(g_0000000141E7D628.high));
    }
};
inline unsigned long long Roll_1ABF70(Seed_1ABF70* pSeed)
{
    unsigned long long nNew = pSeed->low * 0x6AC690C5ull + pSeed->high;
    pSeed->high = *(unsigned int*)((char*)&nNew + 4);
    pSeed->low = *(unsigned int*)&nNew;
    return pSeed->low;
}
inline unsigned SEED_RollLimited(Seed_1ABF70* pSeed, const int& max)
{
    if (max <= 0)
        return 0;
    if ((max - 1) & max)
        return (unsigned)Roll_1ABF70(pSeed) % max;
    return (unsigned)Roll_1ABF70(pSeed) & (max - 1);
}
// A number below max from the player unit's pSeed, or from the client's own pSeed while there is no player unit.
// 0x000000014016E620
int sub_000000014016E620(int max)
{
    static Initialize_1ABF70 initialize;
    if (!sub_000000014006B290(g_PlayerIndex))
        return SEED_RollLimited(&g_0000000141E7D628, max);
    auto unit = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(unit);
    return SEED_RollLimited(&unit->pSeed, max);
}
