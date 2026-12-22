#include "D2Assert.h"

struct Record_1401B7560
{
    char aData[0x2EC];
};

// The two coordinates the unit's position query returns.
struct Room_140076480
{
    int nX;                                 // 0x00
    int pad04;
    int nY;                                 // 0x08
};

struct Object_1402019A0;

// The skill state this function fills: the rolled value and the cast position.
struct SkillState_1401C4ED0
{
    char pad00[0x24];
    int nValue;                             // 0x24
    char pad28[0x2C - 0x28];
    int nX;                                 // 0x2C
    int nY;                                 // 0x30
};

struct Holder_140283FB0
{
    char pad00[0x18];
    SkillState_1401C4ED0* pState;           // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned id;                            // 0x08
    char pad0C[0x100 - 0x0C];
    Holder_140283FB0* pHolder;              // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
Room_140076480* sub_0000000140076480(D2UnitStrc* pUnit);   // 0x0000000140076480
// iblis: differs takes the unit type used here
int sub_00000001402C1610(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1610

struct Seed_1401C4ED0
{
    unsigned int nLow;
    unsigned int nHigh;
};

inline void InitLowSeed(Seed_1401C4ED0* pSeed, unsigned nLow)
{
    pSeed->nLow = nLow;
    pSeed->nHigh = 666;
}

__forceinline unsigned RandomSeed(Seed_1401C4ED0* pSeed)
{
    unsigned long long n = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nHigh = unsigned(n >> 32);
    pSeed->nLow = unsigned(n);
    return unsigned(n);
}

__forceinline unsigned LimitedSeed(Seed_1401C4ED0* pSeed, int nMaximum)
{
    if (nMaximum <= 0)
        return 0;
    if ((nMaximum - 1) & nMaximum)
        return RandomSeed(pSeed) % unsigned(nMaximum);
    return RandomSeed(pSeed) & unsigned(nMaximum - 1);
}

// Rolls the skill's value between its two calculated bounds (seeded from the unit's position and id, at least 1) and
// records it with the cast position in the unit's skill state.
// 0x00000001401C4ED0
int sub_00000001401C4ED0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char nVersion = !pUnit ? 0 : pUnit->tableIndex;
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return 0;
    SkillState_1401C4ED0* pState = pUnit->pHolder->pState;
    if (!pState)
        return 0;
    Room_140076480* pPos = sub_0000000140076480(pUnit);
    if (!pPos)
        return 0;
    int nMin = sub_00000001402C1610(nVersion, (Object_1402019A0*)pUnit, *(int*)&pRecord->aData[0x190], nSkillId, nSkillLevel);
    int nMax = sub_00000001402C1610(nVersion, (Object_1402019A0*)pUnit, *(int*)&pRecord->aData[0x194], nSkillId, nSkillLevel);
    Seed_1401C4ED0 tSeed;
    InitLowSeed(&tSeed, pPos->nY + pUnit->id);
    int nValue = nMin + LimitedSeed(&tSeed, nMax - nMin);
    if (nValue < 1)
        nValue = 1;
    pState->nValue = nValue;
    pState->nX = pPos->nX;
    pState->nY = pPos->nY;
    return 1;
}
