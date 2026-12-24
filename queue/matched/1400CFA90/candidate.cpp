// Periodic timer step: in state 0 refreshes every 10 seconds, copying a flag from the owner; in later states fires
// after a random 4.5 to 7.5 seconds. Each firing notifies and updates the object. Always returns true.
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
inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
inline int SEED_RollRangedRandomNumber(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMin >= nMax)
        return nMin;
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1);
}
struct Settings_1400CFA90
{
    char aUnk00[0xEA];
    unsigned char nFlag;                    // 0xEA
};
struct D2UnitStrc;
struct sub_00000001400D03A0_Object;
int sub_000000014006C1A0(D2UnitStrc* pUnit, int bIdle);              // 0x000000014006C1A0
void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);     // 0x00000001400CB3B0
struct Timer_1400CFA90
{
    char aUnk00[0xC];
    unsigned int nState;                    // 0x0C
    Settings_1400CFA90** ppSettings;        // 0x10
    char aUnk18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char aUnk30[0x2C];
    int nFlag;                              // 0x5C
    char aUnk60[0xD8];
    long long nNextTick;                    // 0x138
};
// 0x00000001400CFA90
bool sub_00000001400CFA90(Timer_1400CFA90* pThis)
{
    long long nNow = GetTickCount64();
    if (pThis->nState == 0)
    {
        if (pThis->nNextTick < nNow)
        {
            pThis->nNextTick = nNow + 10000;
            pThis->nFlag = (*pThis->ppSettings)->nFlag;
            sub_000000014006C1A0(reinterpret_cast<D2UnitStrc*>(pThis), 1);
            sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(pThis));
        }
    }
    else if (pThis->nState >= 1)
    {
        if (pThis->nNextTick < nNow)
        {
            pThis->nNextTick = nNow + SEED_RollRangedRandomNumber(&pThis->tSeed, 4500, 7499);
            sub_000000014006C1A0(reinterpret_cast<D2UnitStrc*>(pThis), 0);
            sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(pThis));
        }
    }
    return true;
}
