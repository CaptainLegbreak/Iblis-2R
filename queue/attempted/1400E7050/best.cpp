extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct MonStats_1400E7050
{
    char pad0[0x98];
    int aModeFrames[0x14];                  // 0x98
    char padE8[1];
    unsigned char nIdleFrame;               // 0xE9
    char padEA[4];
    unsigned char nStartFrame;              // 0xEE
};
struct UnitData_1400E7050
{
    MonStats_1400E7050* pStats;             // 0x00
};
struct Seed_1400E7050
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct Unit_1400E7050
{
    char pad0[0xC];
    unsigned int nMode;                     // 0x0C
    UnitData_1400E7050* pData;              // 0x10
    char pad18[0x10];
    Seed_1400E7050 tSeed;                   // 0x28
    char pad30[0x2C];
    int nFrame;                             // 0x5C
    char pad60[0x138 - 0x60];
    long long nNextIdle;                    // 0x138
};
void sub_0000000140075CF0(Unit_1400E7050* pUnit, int nMode);   // 0x0000000140075CF0
void sub_00000001400E2A20(Unit_1400E7050* pUnit);   // 0x00000001400E2A20
void sub_00000001401425C0(Unit_1400E7050* pUnit);   // 0x00000001401425C0

inline unsigned int RollRandom_1400E7050(Seed_1400E7050* pSeed)
{
    unsigned long long n = (unsigned long long)pSeed->nLow * 0x6AC690C5 + pSeed->nHigh;
    pSeed->nLow = (unsigned int)n;
    pSeed->nHigh = (unsigned int)(n >> 32);
    return (unsigned int)n;
}

// 0x00000001400E7050
bool sub_00000001400E7050(Unit_1400E7050* pUnit)
{
    unsigned long long nNow = GetTickCount64();
    if (pUnit->nNextIdle < (long long)nNow) {
        pUnit->nNextIdle = nNow + (int)(RollRandom_1400E7050(&pUnit->tSeed) % 10000 + 20000);
        pUnit->nFrame = pUnit->pData->pStats->nStartFrame;
        sub_0000000140075CF0(pUnit, 3);
        sub_00000001400E2A20(pUnit);
    }
    unsigned int nMode = pUnit->nMode;
    if (nMode >= 3) {
        MonStats_1400E7050* pStats = pUnit->pData->pStats;
        if (pUnit->nFrame >= pStats->aModeFrames[nMode] - 0x100) {
            pUnit->nFrame = pStats->nIdleFrame;
            sub_0000000140075CF0(pUnit, 0);
            sub_00000001400E2A20(pUnit);
        }
    }
    sub_00000001401425C0(pUnit);
    return false;
}
