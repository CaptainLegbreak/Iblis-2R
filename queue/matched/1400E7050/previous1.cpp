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
struct Settings_1400E7050
{
    char aUnk00[0x98];
    int aLimits[4];                         // 0x98: by state
    char aUnkA8[0xE9 - 0xA8];
    unsigned char nResetFlag;               // 0xE9
    char aUnkEA[0xEE - 0xEA];
    unsigned char nFlag;                    // 0xEE
};
struct D2UnitStrc;
struct sub_00000001400E7A30_Object;
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nUnused);              // 0x0000000140075CF0
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);     // 0x00000001400E2A20
struct Timer_1400E7050;
void sub_00000001401425C0(Timer_1400E7050* pThis);                    // 0x00000001401425C0
struct Timer_1400E7050
{
    char aUnk00[0xC];
    unsigned int nState;                    // 0x0C
    Settings_1400E7050** ppSettings;        // 0x10
    char aUnk18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char aUnk30[0x2C];
    int nFlag;                              // 0x5C
    char aUnk60[0xD8];
    long long nNextTick;                    // 0x138
};
// Timer step: after a random 20 to 30 seconds it takes the owner's flag and moves to state 3; from state 3 on a flag that
// has come within 0x100 of the state's limit is reset to the owner's reset value. Then runs the follow-up step.
// Always returns false.
// 0x00000001400E7050
bool sub_00000001400E7050(Timer_1400E7050* pThis)
{
    long long nNow = GetTickCount64();
    if (pThis->nNextTick < nNow)
    {
        pThis->nNextTick = nNow + SEED_RollRangedRandomNumber(&pThis->tSeed, 20000, 29999);
        pThis->nFlag = (*pThis->ppSettings)->nFlag;
        sub_0000000140075CF0(reinterpret_cast<D2UnitStrc*>(pThis), 3);
        sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pThis));
    }
    if (pThis->nState >= 3)
    {
        Settings_1400E7050* pSettings = *pThis->ppSettings;
        if (pThis->nFlag >= pSettings->aLimits[pThis->nState] - 0x100)
        {
            pThis->nFlag = pSettings->nResetFlag;
            sub_0000000140075CF0(reinterpret_cast<D2UnitStrc*>(pThis), 0);
            sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pThis));
        }
    }
    sub_00000001401425C0(pThis);
    return false;
}
