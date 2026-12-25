// Seeds a unit-like record: from the parent seed when there is one, otherwise from the performance counter (and
// counts how often that happened); keeps the start value and sets the seed to it.
#include "D2Assert.h"

union _LARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        long HighPart;
    };
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Seeded_14032B0D0
{
    char p00[0x28];
    D2SeedStrc tSeed;                       // 0x28
    unsigned int nInitSeed;                 // 0x30
};

extern unsigned int g_0000000141D25914;   // 0x0000000141D25914

inline void SEED_InitSeed(D2SeedStrc* pSeed)
{
    pSeed->nLowSeed = 1;
    pSeed->nHighSeed = 666;
}

inline void SEED_InitLowSeed(D2SeedStrc* pSeed, unsigned int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

// 0x000000014032B0D0
void sub_000000014032B0D0(Seeded_14032B0D0* pUnit, D2SeedStrc* pParentSeed)
{
    // Inferred: the first two uses go through a reference, which keeps the image's store order in the counter branch.
    Seeded_14032B0D0*& rUnit = pUnit;
    D2_ASSERT(rUnit);
    SEED_InitSeed(&rUnit->tSeed);
    unsigned int nSeed;
    if (pParentSeed)
    {
        nSeed = SEED_RollRandomNumber(pParentSeed);
    }
    else
    {
        ++g_0000000141D25914;
        _LARGE_INTEGER tCounter;
        QueryPerformanceCounter(&tCounter);
        nSeed = tCounter.LowPart & 0x7FFFFFFF;
    }
    pUnit->nInitSeed = nSeed;
    SEED_InitLowSeed(&pUnit->tSeed, nSeed);
}
