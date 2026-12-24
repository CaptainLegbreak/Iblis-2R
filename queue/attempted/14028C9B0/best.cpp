// Rolls a number in [nMin, nMax] from a seed (nMin when the range is empty): the seed's step (low * 0x6AC690C5 +
// high), then a mask for a power-of-two range or an unsigned modulo otherwise.

struct Seed_00000001400F5E10
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

inline unsigned int SEED_RollRandomNumber(Seed_00000001400F5E10* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_00000001400F5E10* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
struct Unit{char pad[0x28];Seed_00000001400F5E10 seed;};
struct Context{void* pad;Unit* unit;char reserved[0x34];bool random;};
// 0x14028C9B0
int sub_000000014028C9B0(void*,int min,int max,void*,Context* context){if(!context||!context->unit)return 0;if(context->random){if(min>=max)return min;return min+SEED_RollLimitedRandomNumber(&context->unit->seed,max-min+1);}return sub_00000001400F5E10(&context->unit->seed,min,max);}
