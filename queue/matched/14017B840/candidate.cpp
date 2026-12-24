#include "D2Assert.h"

struct Unit;
struct Unit_140067500;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char _unk0x008[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char _unk0x040[0x1BD - 0x40];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

struct Record_1400C5F30
{
    char _unk0x00[0x25];
    unsigned char nFlags25;                 // 0x25
    char _unk0x26[0x1CC - 0x26];
};

struct Record_1401B7560
{
    char _unk0x00[0x140];
    short wSrvMissile;                      // 0x140
    char _unk0x142[0x166 - 0x142];
    short wState;                           // 0x166
    char _unk0x168[0x2EC - 0x168];
};

struct Tables_14017B840
{
    char _unk0x00[0x1160];
    int nMissiles;                          // 0x1160
    char _unk0x1164[0x1268 - 0x1164];
    int nStates;                            // 0x1268
};

struct D2DataTablesSlotStrc
{
    Tables_14017B840* pDataTables;
    void* pUnused08;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags);   // 0x000000014006D0B0
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
void* sub_0000000140110210(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400CAD10(void* pTarget, int nCount, int nMode, int nArg3, int nArg4, int nArg5, int nArg6);   // 0x00000001400CAD10

__forceinline D2DataTablesSlotStrc* DATATBLS_GetSlot(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_aDataTables[nVersion];
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// When a hit lands: sends the skill's missile from the unit at the hit unit's owner, and applies the skill's state to the unit.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014017B840
int sub_000000014017B840(int nMode, D2UnitStrc* pUnit, D2UnitStrc* pHit, int nUnused, int nSkill, int nLevel, int nCastId)
{
    ParamHold<int> tSkill(nSkill);
    if (nMode || !pUnit || !pHit)
    {
        return 0;
    }

    D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pHit)));
    if (!pOwner || !sub_000000014006D0B0(pUnit, pOwner, -1))
    {
        return 0;
    }

    const unsigned char nVersion = pUnit->nDataSet;
    if (!(sub_00000001400C5F30(nVersion, pHit->dwClassId)->nFlags25 & 2))
    {
        return 0;
    }

    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nVersion, tSkill.v);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissile = pSkillsTxtRecord->wSrvMissile;
    if (nMissile < 0)
    {
        return 0;
    }
   if (nMissile >= DATATBLS_GetSlot(nVersion)->pDataTables->nMissiles)
    {
        return 0;
    }

    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x20;
    tParams.nSkillLevel = nLevel;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pUnit;
    tParams.nSkill = tSkill.v;
    tParams.nCastId = nCastId;
    tParams.nMissile = nMissile;
    tParams.nTargetX = UNITS_GetXPosition(pOwner);
    tParams.nTargetY = UNITS_GetYPosition(pOwner);
    sub_0000000140110210(&tParams, 0);

    const short nState = pSkillsTxtRecord->wState;
    if (nState >= 0 && nState < DATATBLS_GetSlot(nVersion)->pDataTables->nStates)
    {
        sub_00000001400CAD10(pUnit, nState, 2, 0, 0, 0, 0);
    }
    return 1;
}
