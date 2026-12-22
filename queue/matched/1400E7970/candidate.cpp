// Ambient sound timer: when it is due, plays sound 0x9C9 at the object one time in ten, then waits a random 0 to 59
// seconds. Always returns true.
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct D2SeedStrc
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
struct Timer_1400E7970
{
    char aUnk00[0x28];
    D2SeedStrc tSeed;                       // 0x28
    char aUnk30[0x108];
    long long nNextTick;                    // 0x138
};

// 0x00000001400E7970
bool sub_00000001400E7970(Timer_1400E7970* pTimer)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pTimer]() mutable -> bool
    {
        auto& pTimer2 = pTimer;
        if ((long long)GetTickCount64() > pTimer2->nNextTick)
        {
            if (SEED_RollRandomNumber(&pTimer2->tSeed) % 100 < 10)
                sub_000000014010F530(0x9C9, pTimer2, nullptr, nullptr, false);
            unsigned long long nNow = GetTickCount64();
            pTimer2->nNextTick = nNow + SEED_RollRandomNumber(&pTimer2->tSeed) % 60 * 1000;
        }
        return true;
    }();
}
