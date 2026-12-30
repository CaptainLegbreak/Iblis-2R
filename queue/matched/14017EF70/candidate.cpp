#include "D2Assert.h"

struct Record_1401B7560
{
    char pad000[0x190];
    int aCalc[2];                           // 0x190
};

struct Object_1401B5340;

// The skill state this function fills: the rolled value and the cast position.
struct SkillState_14017EF70
{
    char pad00[0x24];
    int nValue;                             // 0x24
    char pad28[0x2C - 0x28];
    int nTargetType;                        // 0x2C
    int nTargetId;                                 // 0x30
};

struct Holder_14023D010
{
    char pad00[0x18];
    SkillState_14017EF70* pState;           // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                            // 0x08
    char pad0C[0x100 - 0x0C];
    Holder_14023D010* pHolder;              // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2UnitStrc* sub_000000014006C8A0(D2UnitStrc* pUnit);   // 0x000000014006C8A0
// iblis: differs takes the unit type used here
int sub_000000014028D240(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D240

struct Seed_14017EF70
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
    int nRolls;                             // 0x08

    __forceinline Seed_14017EF70() : nLow(1), nHigh(666), nRolls(0) {}
};

static __forceinline void InitLowSeed(Seed_14017EF70* pSeed, int nLow)
{
    pSeed->nLow = nLow;
    pSeed->nHigh = 666;
    pSeed->nRolls = 0;
}
static __forceinline int UNITS_GetId(const D2UnitStrc* p) { return p ? p->id : -1; }
static __forceinline int UNITS_GetType(const D2UnitStrc* p) { return p ? p->dwUnitType : 6; }
static __forceinline SkillState_14017EF70* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pHolder ? pUnit->pHolder->pState : nullptr;
}

__forceinline unsigned RandomSeed(Seed_14017EF70* pSeed)
{
    unsigned long long n = pSeed->nHigh + 0x6AC690C5ull * pSeed->nLow;
    pSeed->nHigh = unsigned(n >> 32);
    pSeed->nLow = unsigned(n);
    return unsigned(n);
}

__forceinline unsigned LimitedSeed(Seed_14017EF70* pSeed, int nMaximum)
{
    if (nMaximum <= 0)
        return 0;
    if ((nMaximum - 1) & nMaximum)
        return RandomSeed(pSeed) % unsigned(nMaximum);
    return RandomSeed(pSeed) & unsigned(nMaximum - 1);
}

// Rolls the skill's value between its two calculated bounds (seeded from the ids of the unit and its target, at least 1) and
// records it with the target in the unit's skill state.
// 0x000000014017EF70
int sub_000000014017EF70(D2UnitStrc* pUnit, int nSkillId, const int nSkillLevel)
{
    const unsigned char nVersion = !pUnit ? 0 : pUnit->tableIndex;
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    SkillState_14017EF70* pState = GetUsedSkill(pUnit);
    if (!pState)
        return 0;
    D2UnitStrc* pTarget = sub_000000014006C8A0(pUnit);
    if (!pTarget)
        return 0;
    Seed_14017EF70 tSeed;
    InitLowSeed(&tSeed, UNITS_GetId(pTarget));
    tSeed.nLow += UNITS_GetId(pUnit);
    const int nMin = sub_000000014028D240(nVersion, (Object_1401B5340*)pUnit, pRecord->aCalc[0], nSkillId, nSkillLevel);
    const int nMax = sub_000000014028D240(nVersion, (Object_1401B5340*)pUnit, pRecord->aCalc[1], nSkillId, nSkillLevel);
    int nValue = LimitedSeed(&tSeed, nMax - nMin) + nMin;
    nValue = nValue < 1 ? 1 : nValue;
    pState->nValue = nValue;
    pState->nTargetType = UNITS_GetType(pTarget);
    pState->nTargetId = UNITS_GetId(pTarget);
    return 1;
}
