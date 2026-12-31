#include <new>
#include <stdint.h>
typedef unsigned long long Size;
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slots[4];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct WeightedKind
{
    int nKind;                     // 0x00
    int nWeight;                            // 0x04
};
struct Defaults_14027B070
{
    char unk0x00[0x10];
    WeightedKind* pKinds;                   // 0x10
    Size nKinds;                            // 0x18
    char unk0x20[0x50 - 0x20];
};
Defaults_14027B070* sub_000000014027B070(uint8_t nVersion, int nIndex);   // 0x000000014027B070

struct Array_1400850D0;
void sub_00000001400850D0(Array_1400850D0* pThis, unsigned long long nRequired);   // 0x00000001400850D0
struct Kinds
{
    WeightedKind* pData;                    // 0x00
    Size nCount;                            // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bInline : 1;
    WeightedKind aLocal[6];                 // 0x18

    Kinds()
    {
        pData = aLocal;
        nCount = 0;
        nCapacity = 6;
        bInline = 1;
    }
    ~Kinds()
    {
        if (!bInline)
        {
            WeightedKind* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
    void Reserve(Size nRequired) { sub_00000001400850D0((Array_1400850D0*)this, nRequired); }
    void PushBack(const WeightedKind& tValue)
    {
        const Size nIndex = &tValue - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        WeightedKind* pTo = pData + nCount;
        if (nIndex < nCount)
            *pTo = pData[nIndex];
        else
            *pTo = tValue;
        ++nCount;
    }
};

struct OptionalInt
{
    union { int nValue; };                  // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt() : bHasValue(false) {}
    OptionalInt(const int& n) : bHasValue(true) { new (&nValue) int(n); }
};

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}
inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

// Picks one of the kinds that the settings list for a difficulty, by weight. Kind 0 when none are listed, nothing without settings.
// 0x000000014027B100
OptionalInt sub_000000014027B100(uint8_t nVersion, int nIndex, D2SeedStrc* pSeed)
{
    Defaults_14027B070* pDefaults = sub_000000014027B070(nVersion, nIndex);
    if (!pDefaults)
        return OptionalInt();
    if (pDefaults->nKinds == 0)
        return OptionalInt(0);
    Kinds tKinds;
    tKinds.Reserve(pDefaults->nKinds);
    int nTotal = 0;
    for (WeightedKind *p = pDefaults->pKinds, *pEnd = pDefaults->pKinds + pDefaults->nKinds; p != pEnd; ++p)
    {
        if ((unsigned int)p->nKind <= 0x2C && p->nWeight > 0)
        {
            tKinds.PushBack(*p);
            nTotal += p->nWeight;
        }
    }
    int nRoll = SEED_RollLimited(pSeed, nTotal);
    for (WeightedKind *p = tKinds.pData, *pEnd = tKinds.pData + tKinds.nCount; p != pEnd; ++p)
    {
        if (nRoll < p->nWeight)
            return p->nKind;
        nRoll -= p->nWeight;
    }
    return OptionalInt();
}
