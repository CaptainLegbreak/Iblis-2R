// Timer step: every random 23 to 33 seconds copies a value from the settings and fires with mode 3 or 4 at random; in
// states 3 and 4, once the value reaches the state's threshold less 256, resets it and fires with mode 0. Then runs
// the follow-up step. Always returns false.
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
// The ranged roll as this caller has it: the new seed's high half is stored first.
inline int SEED_RollRangedRandomNumber(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMin >= nMax)
        return nMin;
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return nMin + static_cast<unsigned int>(nSeed) % static_cast<unsigned int>(nMax - nMin + 1);
}
struct Settings_1400E6F50
{
    char aUnk00[0x98];
    int aThresholds[0x14];                  // 0x98
    char aUnkE8[1];
    unsigned char nReset;                   // 0xE9
    char aUnkEA[4];
    unsigned char nValue;                   // 0xEE
};
struct D2UnitStrc;
struct sub_00000001400E7A30_Object;
int sub_0000000140075CF0(D2UnitStrc* pUnit, int bIdle);              // 0x0000000140075CF0
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);     // 0x00000001400E2A20
void sub_00000001401425C0(void* pObject);                            // 0x00000001401425C0
struct Timer_1400E6F50
{
    char aUnk00[0xC];
    unsigned int nState;                    // 0x0C
    Settings_1400E6F50** ppSettings;        // 0x10
    char aUnk18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char aUnk30[0x2C];
    int nFlag;                              // 0x5C
    char aUnk60[0xD8];
    long long nNextTick;                    // 0x138
};
// 0x00000001400E6F50
bool sub_00000001400E6F50(Timer_1400E6F50* pThis)
{
    long long nNow = GetTickCount64();
    if (pThis->nNextTick < nNow)
    {
        pThis->nNextTick = nNow + SEED_RollRangedRandomNumber(&pThis->tSeed, 23000, 32999);
        pThis->nFlag = (*pThis->ppSettings)->nValue;
        sub_0000000140075CF0(reinterpret_cast<D2UnitStrc*>(pThis), SEED_RollLimitedRandomNumber(&pThis->tSeed, 2) ? 3 : 4);
        sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pThis));
    }
    if (pThis->nState == 3 || pThis->nState == 4)
    {
        Settings_1400E6F50* pSettings = *pThis->ppSettings;
        if (pThis->nFlag >= pSettings->aThresholds[pThis->nState] - 256)
        {
            pThis->nFlag = pSettings->nReset;
            sub_0000000140075CF0(reinterpret_cast<D2UnitStrc*>(pThis), 0);
            sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pThis));
        }
    }
    sub_00000001401425C0(pThis);
    return false;
}
