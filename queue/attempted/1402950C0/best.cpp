#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2PathStrc
{
    char unk0x00[0x48];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x80 - 0x4C];
    float fDirection;                       // 0x80
    float fNewDirection;                    // 0x84
};

struct Offset_1402950C0
{
    int unk0x00;
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nZ;                                 // 0x0C
};

struct Gfx_1402950C0
{
    char unk0x000[0x448];
    Offset_1402950C0* pOffset;              // 0x448
};

struct Unit
{
    int nUnitType;                          // 0x000
    int nClassId;                           // 0x004
    char unk0x008[0x28 - 0x08];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x030[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
    char unk0x040[0x5C - 0x40];
    int nFrame;                             // 0x05C
    int nNextFrame;                         // 0x060
    char unk0x064[0x78 - 0x64];
    Gfx_1402950C0* pGfx;                    // 0x078
    char unk0x080[0x124 - 0x80];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_1400C5F30
{
    char unk0x000[0x80];
    int nHeightRange;                       // 0x080
    char unk0x084[0x1A0 - 0x84];
    uint8_t nStartFrames;                   // 0x1A0
    char unk0x1A1[0x1CC - 0x1A1];
};
Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId);   // 0x00000001400C5F30
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    return pSeed->nLowSeed;
}

__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

__forceinline D2PathStrc* UNITS_GetPath(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nUnitType != 5);
    return pUnit->pPath;
}

__forceinline float GetDirection(Unit* pUnit)
{
    D2PathStrc* pPath = UNITS_GetPath(pUnit);
    return pPath ? pPath->fDirection : 0.0f;
}

__forceinline void SetDirection(Unit* pUnit, uint8_t nDirection)
{
    D2PathStrc* pPath = UNITS_GetPath(pUnit);
    if (pPath)
    {
        const float fDirection = static_cast<float>(nDirection & 0x3F);
        pPath->fDirection = fDirection;
        pPath->fNewDirection = fDirection;
    }
}

// Sets up a freshly made missile from the unit that made it: a random height, that unit's direction, and a random first frame.
// 0x00000001402950C0
void sub_00000001402950C0(Unit* pMissile, int nOwnerId)
{
    const Record_1400C5F30* pRecord = sub_00000001400C5F30(pMissile ? pMissile->nVersion : 0, pMissile ? pMissile->nClassId : -1);
    if (!pRecord)
        return;
    Unit* pOwner = pMissile && (pMissile->dwFlags & 0x200000) ? sub_0000000140067470(nOwnerId, 3) : sub_0000000140067470(nOwnerId, 3);
    if (!pOwner)
        return;
    int nHeight = 0;
    if (pRecord->nHeightRange > 0)
        nHeight = SEED_RollLimited(&pOwner->tSeed, pRecord->nHeightRange) - pRecord->nHeightRange / 2;
    if (pMissile && pMissile->pGfx && pMissile->pGfx->pOffset)
    {
        Offset_1402950C0* pOffset = pMissile->pGfx->pOffset;
        pOffset->nZ = nHeight << 11;
        pOffset->nX = 0;
        pOffset->nY = 0;
    }
    SetDirection(pMissile, static_cast<uint8_t>(static_cast<int>(GetDirection(pOwner))));
    D2PathStrc* pPath = UNITS_GetPath(pMissile);
    if (pPath)
        pPath->dwFlags |= 0x40;
    const int nFrame = SEED_RollLimited(&pMissile->tSeed, pRecord->nStartFrames) << 8;
    pMissile->nFrame = nFrame;
    pMissile->nNextFrame = nFrame;
}
