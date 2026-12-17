// Rolls a number in [nMin, nMax] from a seed (nMin when the range is empty): the seed's step (low * 0x6AC690C5 +
// high), then a mask for a power-of-two range or an unsigned modulo otherwise.

struct Seed_0000000140116E40
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

inline unsigned int SEED_RollRandomNumber(Seed_0000000140116E40* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_0000000140116E40* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
struct Unit{char pad[0x28];Seed_0000000140116E40 seed;};
struct Context{void* pad;Unit* unit;char reserved[0x34];bool random;};
// 0x1402C0D80
int sub_00000001402C0D80(void*,int min,int max,void*,Context* context){if(!context||!context->unit)return 0;if(context->random){if(min>=max)return min;return min+SEED_RollLimitedRandomNumber(&context->unit->seed,max-min+1);}return sub_0000000140116E40(&context->unit->seed,min,max);}
