// Steps a unit's idle animation: a counter that starts at a random phase; every 64th step puts the unit in mode 1, and
// a unit in mode 2 goes back to mode 0 with the counter moved on at random. Then its
// other step runs.
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Ctx_1400CF6D0
{
    char unk0x000[0xC];
    int nMode;                              // 0x0C
    char unk0x010[0x28 - 0x10];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x030[0x128 - 0x30];
    int bStarted;                           // 0x128
    char unk0x12C[0x138 - 0x12C];
    unsigned long long nStep;               // 0x138
};

void sub_000000014006E4A0(char* pSet, const void* ppItem);   // 0x000000014006E4A0
void UNITS_SetAnimStartFrame(void* pCtx);   // 0x0000000140238090
// iblis: differs the same record under this unit's own type name
void UNITSND_UpdateModeSound(void* pCtx);   // 0x000000014011D1A0
// iblis: differs the same record under this unit's own type name
void* sub_0000000140244490();   // 0x0000000140244490
// iblis: differs the same record under this unit's own type name

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, const int& nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Tells the unit's animation and the list of changed units that the mode is new.
inline void NotifyMode(Ctx_1400CF6D0* pThis)
{
    UNITS_SetAnimStartFrame(pThis);
    char* pBase = (char*)sub_0000000140244490();
    void* pItem = pThis;
    sub_000000014006E4A0(pBase + 0x148, &pItem);
}

// 0x00000001400CF6D0
bool sub_00000001400CF6D0(Ctx_1400CF6D0* pThis)
{
    if (!pThis->bStarted)
    {
        const int nStart = SEED_RollLimitedRandomNumber(&pThis->tSeed, 64);
        pThis->bStarted = 1;
        pThis->nStep = nStart;
    }
    if (!((long long)pThis->nStep % 64) && pThis->nMode != 1)
    {
        pThis->nMode = 1;
        NotifyMode(pThis);
    }
    ++pThis->nStep;
    if (pThis->nMode == 2)
    {
        const int nMore = SEED_RollLimitedRandomNumber(&pThis->tSeed, 64);
        pThis->nMode = 0;
        pThis->nStep += nMore;
        NotifyMode(pThis);
    }
    UNITSND_UpdateModeSound(pThis);
    return true;
}
