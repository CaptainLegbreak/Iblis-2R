// SUnitNpc.cpp: a value rolled around the base: base - 5 + roll(10), clamped to [5, 99].

struct D2SeedStrc;

int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00

// 0x0000000140540DF0
int sub_0000000140540DF0(int nBase, D2SeedStrc* pSeed)
{
    int nValue = nBase - 5 + SEED_RollLimitedRandomNumber(pSeed, 10);
    nValue = nValue > 5 ? nValue : 5;
    return nValue < 99 ? nValue : 99;
}
