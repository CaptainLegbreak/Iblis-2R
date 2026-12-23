#include "D2Assert.h"

// Client missile: sets a homing missile's target (D2Client/UNIT). With a live target the path follows the unit; without one
// it aims at the missile's own position plus the offset kept in its missile data. Then the missile's frames come from
// Missiles.txt's calc and, close to the target, the path is refreshed.

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Unit;
struct Unit_14006EC60;
struct Unit_1402CAF80;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x10 - 0x08];
    unsigned short nTargetPosX;             // 0x10
    unsigned short nTargetPosY;             // 0x12
    char _unk0x14[0x70 - 0x14];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char _unk0x08[0x10 - 0x08];
    int dwPosX;                             // 0x10
    int dwPosY;                             // 0x14
};

struct D2MissileDataStrc
{
    char _unk0x00[0x0E];
    short nSkillLevel;                      // 0x0E
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x14 - 0x12];
    float flCurrentFrame;                   // 0x14
    char _unk0x18[0x30 - 0x18];
    int nData;                              // 0x30
    unsigned int nOffset;                   // 0x34
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0xBC];
    unsigned int dwCalcFrames;              // 0xBC
};

Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
int MISSILE_EvaluateMissileFormula(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x00000001402C1B20
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
int sub_00000001402CAF80(Unit_1402CAF80* pUnit, int nX, int nY);   // 0x00000001402CAF80

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return !pUnit->mode || pUnit->mode == 17;
    case 1:
        return !pUnit->mode || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3)
    {
        return pUnit->pMissileData;
    }
    return nullptr;
}

inline int MISSILE_GetSkillLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
    {
        return 0;
    }
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
    {
        return 0;
    }
    return pData->nSkillLevel;
}

inline void MISSILE_SetTotalFrames(D2UnitStrc* pUnit, int nFrames)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        int nClamped = nFrames > -32768 ? nFrames : -32768;
        nClamped = nClamped < 32767 ? nClamped : 32767;
        pUnit->pMissileData->nTotalFrames = (short)nClamped;
    }
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* pUnit, int nFrame)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        pUnit->pMissileData->flCurrentFrame = (float)(nFrame * 40);
    }
}

inline int* MISSILE_GetDataPtr(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        return &pUnit->pMissileData->nData;
    }
    return nullptr;
}

inline void MISSILE_SetData(D2UnitStrc* pUnit, int nData)
{
    int* pData = MISSILE_GetDataPtr(pUnit);
    if (pData)
    {
        *pData = nData;
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    pPath->nTargetType = pTarget->dwUnitType;
    pPath->nTargetId = pTarget->dwUnitId;
}

inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline void PATH_SetTargetPosition(D2DynamicPathStrc* pPath, int nX, int nY)
{
    if (pPath)
    {
        pPath->nTargetPosX = (unsigned short)nX;
        pPath->nTargetPosY = (unsigned short)nY;
        pPath->pTargetUnit = nullptr;
    }
}

// 0x00000001401238F0
void sub_00000001401238F0(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    unsigned char nDataSet;
    int nClassId;
    if (!pMissile)
    {
        nDataSet = 0;
        nClassId = -1;
    }
    else
    {
        nDataSet = pMissile->nDataSet;
        nClassId = pMissile->dwClassId;
    }

    Record_1400DD730* pRecord = sub_00000001400DD730(nDataSet, nClassId);
    if (!pRecord)
    {
        return;
    }

    if (pTarget && ((pTarget->dwFlagEx & 0x10000) || UNITS_IsDead(pTarget)))
    {
        pTarget = nullptr;
    }

    const int nLevel = MISSILE_GetSkillLevel(pMissile) - 1;
    const int nId = pMissile ? pMissile->dwClassId : -1;
    const int nFrames = MISSILE_EvaluateMissileFormula(nDataSet, pMissile, (D2UnitStrc*)sub_000000014006EC60((Unit_14006EC60*)pMissile), pRecord->dwCalcFrames, nId, nLevel);
    D2_ASSERT(pMissile);
    MISSILE_SetTotalFrames(pMissile, nFrames);
    MISSILE_SetCurrentFrame(pMissile, nFrames);

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
    int nDistance;
    if (pTarget)
    {
        PATH_SetTargetUnit(pPath, pTarget);
        MISSILE_SetData(pMissile, 5);
        nDistance = UNITS_GetDistanceToOtherUnit(pMissile, pTarget);
    }
    else
    {
        unsigned int nOffset = 0;
        D2MissileDataStrc* pData = MISSILE_GetData(pMissile);
        if (pData && &pData->nOffset)
        {
            nOffset = pData->nOffset;
        }
        const short nOffsetX = (short)nOffset;
        const short nOffsetY = (short)(nOffset >> 16);
        const int nX = UNITS_GetX(pMissile) + nOffsetX;
        const int nY = UNITS_GetY(pMissile) + nOffsetY;

        PATH_SetTargetPosition(pPath, nX, nY);
        MISSILE_SetData(pMissile, 6);
        nDistance = sub_00000001402CAF80((Unit_1402CAF80*)pMissile, nX, nY);
    }

    if (nDistance < 25)
    {
        sub_000000014026B2A0(pPath, pMissile, 0, 1);
    }
}
