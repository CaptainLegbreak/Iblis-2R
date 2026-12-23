#include "D2Assert.h"
#include <algorithm>

struct D2UnitStrc;
struct D2GameStrc;
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc
{
    char pad00[0x70];
    D2UnitStrc* pTargetUnit;        // 0x70
    int nTargetType;                // 0x78
    int nTargetId;                  // 0x7C
};
struct D2MissileDataStrc
{
    char pad00[6];
    short nTargetRange;             // 0x06
    char pad08[0x14];
    unsigned dwMissileFlags;        // 0x1C
    int nSourceType;                // 0x20
    int nSourceId;                  // 0x24
};
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    char pad08[8];
    D2MissileDataStrc* pMissileData;    // 0x10
    char pad18[0x20];
    D2DynamicPathStrc* pDynamicPath;    // 0x38
    char pad40[0xA8];
    int nOwnerType;                     // 0xE8
    int nOwnerId;                       // 0xEC
    int nLastAttackerType;              // 0xF0
    int nLastAttackerId;                // 0xF4
    char padF8[0x30];
    unsigned secondaryFlags;            // 0x128
    char pad12C[0x91];
    unsigned char nVersion;             // 0x1BD
};
struct Record_1400DD730 { char pad00[0x24]; unsigned char nFlags; };

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_000000014027DA70(D2UnitStrc* pUnit);   // 0x000000014027DA70
int sub_000000014027DAD0(D2UnitStrc* pUnit);   // 0x000000014027DAD0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2UnitStrc* sub_00000001403EFA10(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403EFA10
D2UnitStrc* sub_0000000140402A40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, D2UnitStrc* pTarget, D2CoordStrc* pCoord);   // 0x0000000140402A40
// iblis: differs its result is this function's result

static __forceinline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

static __forceinline D2UnitStrc* GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}

static __forceinline int GetTargetRange(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTargetRange;
}

// 0x0000000140402C60
D2UnitStrc* sub_0000000140402C60(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nKind)
{
    D2GameStrc* pLocalGame = pGame;
    D2UnitStrc* pOwner = GetOwner(pLocalGame, pUnit);
    D2UnitStrc* pTarget = GetTargetUnit(pLocalGame, pUnit);
    if (pTarget == pUnit)
        pTarget = nullptr;
    if (!pTarget)
        pTarget = sub_00000001403EFA10(pLocalGame, pUnit);

    int nRange = GetTargetRange(pUnit);
    D2CoordStrc tCoord = { sub_000000014027DA70(pUnit), sub_000000014027DAD0(pUnit) };
    nRange = std::max(nRange, 1);

    D2UnitStrc* pResult = nullptr;
    switch (nKind)
    {
    case 0:
        pResult = pOwner;
        break;
    case 1:
        if (pUnit->dwUnitType == 3)
        {
            Record_1400DD730* pRecord = sub_00000001400DD730(pUnit->nVersion, pUnit->dwClassId);
            if (pRecord && (pRecord->nFlags & 1))
            {
                D2MissileDataStrc* pData = pUnit->pMissileData;
                if (pData && pData->nSourceId != -1)
                    pResult = sub_00000001403772D0(pLocalGame, pData->nSourceType, pData->nSourceId);
            }
        }
        break;
    case 2:
        if (pTarget)
            pResult = pTarget;
        else
            pResult = sub_0000000140402A40(pLocalGame, pUnit, nRange, pUnit, &tCoord);
        break;
    case 3:
        if (pOwner)
        {
            D2UnitStrc* pOwnerTarget = GetTargetUnit(pLocalGame, pOwner);
            if (pOwnerTarget != pOwner)
                pResult = pOwnerTarget;
        }
        break;
    case 4:
        if (pUnit->secondaryFlags & 0x20000)
            pResult = sub_00000001403772D0(pLocalGame, pUnit->nLastAttackerType, pUnit->nLastAttackerId);
        break;
    case 5:
        pResult = sub_0000000140402A40(pLocalGame, pUnit, nRange, pUnit, nullptr);
        break;
    case 6:
        pResult = sub_0000000140402A40(pLocalGame, pUnit, nRange, pTarget, &tCoord);
        break;
    case 7:
        if (pOwner)
            pResult = sub_0000000140402A40(pLocalGame, pUnit, nRange, pOwner, nullptr);
        break;
    }
    return pResult;
}
