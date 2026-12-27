#include "D2Assert.h"
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct D2GfxMotionStrc
{
    unsigned int dwFlags;                   // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nZ;                                 // 0x0C
    int nVelocityX;                         // 0x10
    int nVelocityY;                         // 0x14
    int nVelocityZ;                         // 0x18
    int nAccelerationX;                     // 0x1C
    int nAccelerationY;                     // 0x20
    int nAccelerationZ;                     // 0x24
    int nTargetX;                           // 0x28
    int nTargetY;                           // 0x2C
    int nTargetZ;                           // 0x30
    int nOffsetX;                           // 0x34
    int nOffsetY;                           // 0x38
    int nOffsetZ;                           // 0x3C
    int nBounces;                           // 0x40
    int nBouncePercent;                     // 0x44
    float fDuration;                        // 0x48
    int nFloorZ;                            // 0x4C
};

struct D2UnitGfxDataStrc
{
    char _unk0x00[0x448];
    D2GfxMotionStrc* pMotion;               // 0x448
};

struct D2MissileDataStrc
{
    char _unk0x00[0xC];
    short nSkill;                           // 0x0C
    short nSkillLevel;                      // 0x0E
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char _unk0x040[0x78 - 0x40];
    D2UnitGfxDataStrc* p78Holder;            // 0x078
    char _unk0x080[0x12C - 0x80];
    int dwOwnerGUID;                        // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short nIndex;                   // 0x4E
    char _unk0x50[0x90 - 0x50];
    int nA;                           // 0x90 the bounces a child is given
    int nB;                     // 0x94 the speed it keeps, in percent
    int nC;                          // 0x98 the frames it stays in the air
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    char _unk0x44[0x68 - 0x44];
    int castId;                            // 0x68
    char _unk0x6C[0x98 - 0x6C];
};

struct Unit;
struct Unit_140067500;
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210

// The helpers defined inline have no call here: the link inlined them.
inline unsigned char UnitGetGameVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

inline unsigned int UnitGetClass(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwClassId;
}

inline int UnitGetType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int PathGetX(const D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PathGetY(const D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UnitGetGameX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PathGetX(pUnit->pDynamicPath);
        return 0;
    }
}

inline int UnitGetGameY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PathGetY(pUnit->pDynamicPath);
        return 0;
    }
}

inline int MissileGetSkill(D2UnitStrc* pMissile)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return 0;
    D2MissileDataStrc* pMissileData = pMissile->pMissileData;
    if (!pMissileData)
        return 0;
    return pMissileData->nSkill;
}

inline int MissileGetSkillLevel(D2UnitStrc* pMissile)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return 0;
    D2MissileDataStrc* pMissileData = pMissile->pMissileData;
    if (!pMissileData)
        return 0;
    return pMissileData->nSkillLevel;
}

inline int GetUnitCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline D2GfxMotionStrc* GetMotion(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->p78Holder)
        return nullptr;
    return pUnit->p78Holder->pMotion;
}

inline void MotionSetBounce(D2UnitStrc* pUnit, int nBounces, int nPercent)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (!pMotion)
        return;
    pMotion->dwFlags |= 4;
    pMotion->nBounces = nBounces;
    pMotion->nBouncePercent = nPercent;
}

inline void MotionSetDuration(D2UnitStrc* pUnit, int nHeight, int nFrames)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (!pMotion)
        return;
    pMotion->dwFlags |= 2;
    const int nTime = nFrames > 1 ? nFrames : 1;
    pMotion->fDuration = (float)(nTime * 40);
    pMotion->nX = 0;
    pMotion->nY = 0;
    pMotion->nZ = nHeight << 11;
    if (pMotion->nAccelerationZ == 0)
        pMotion->nAccelerationZ = -4096;
    pMotion->nVelocityX = 0;
    pMotion->nVelocityY = 0;
    pMotion->nVelocityZ = -pMotion->nZ - pMotion->nAccelerationZ * nTime * nTime / 2;
    pMotion->nVelocityZ /= nTime;
}

inline void MotionClearDuration(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GetMotion(pUnit);
    if (!pMotion)
        return;
    pMotion->dwFlags &= ~2u;
}

// 0x00000001401061D0
int sub_00000001401061D0(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    const unsigned char nVersion = UnitGetGameVersion(pMissile);
    Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, UnitGetClass(pMissile));
    if (!pRecord || pRecord->nIndex < 0)
        return 1;
    D2MissileStrc tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 0x21;
    tParams.pOwner = (D2UnitStrc*)sub_0000000140067500((Unit_140067500*)pMissile);
    tParams.nX = UnitGetGameX(pMissile);
    tParams.nY = UnitGetGameY(pMissile);
    tParams.nSkill = MissileGetSkill(pMissile);
    tParams.nSkillLevel = MissileGetSkillLevel(pMissile);
    tParams.castId = GetUnitCastId(pMissile);
    tParams.nMissile = pRecord->nIndex;
    tParams.nTargetX = sub_0000000140236BE0(pMissile);
    tParams.nTargetY = sub_0000000140236C40(pMissile);
    D2UnitStrc* pChild = (D2UnitStrc*)MISSILE_CreateClientMissile(&tParams, 0);
    if (pChild)
    {
        MotionSetBounce(pChild, pRecord->nA, pRecord->nB);
        MotionSetDuration(pChild, 0, pRecord->nC);
        MotionClearDuration(pChild);
    }
    return 1;
}
