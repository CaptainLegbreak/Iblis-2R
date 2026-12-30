#include "D2Assert.h"
extern "C" float __cdecl ceilf(float fValue);   // 0x0000000141518C38

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x20 - 0x08];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char unk0x28[0x58 - 0x28];
    int nUnitSize;                          // 0x58
    char unk0x5C[0x68 - 0x5C];
    unsigned short nCollision68;            // 0x68
    char unk0x6A[6];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
    char unk0x80[0xA0 - 0x80];
    int nVelocityA0;                        // 0xA0
};
struct D2MissileDataStrc
{
    char unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char unk0x12[2];
    float fCurrentFrame;                    // 0x14
    char unk0x18[0x30 - 0x18];
    int nFlags;                             // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[4];
    D2MissileDataStrc* pMissileData;        // 0x10
    char unk0x18[0x38 - 0x18];
    D2DynamicPathStrc* pPath;               // 0x38
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned short sub_0000000140264600(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask);   // 0x0000000140264600
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_0000000140224420(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x0000000140224420

__forceinline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}
__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* ptUnit)
{
    D2_ASSERT(ptUnit);
    D2_ASSERT(ptUnit->dwUnitType != 5);
    return ptUnit->pPath;
}
__forceinline D2MissileDataStrc* MISSILE_GetMissileData(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType != 3)
        return nullptr;
    return pMissile->pMissileData;
}
__forceinline int* MISSILE_GetFlagsAddress(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return &pMissile->pMissileData->nFlags;
    return nullptr;
}
__forceinline int MISSILE_GetFlags(D2UnitStrc* pMissile)
{
    int* pFlags = MISSILE_GetFlagsAddress(pMissile);
    if (!pFlags)
        return 0;
    return *pFlags;
}
__forceinline void MISSILE_SetFlags(D2UnitStrc* pMissile, int nFlags)
{
    int* pFlags = MISSILE_GetFlagsAddress(pMissile);
    if (pFlags)
        *pFlags = nFlags;
}
__forceinline unsigned short PATH_GetCollision(D2DynamicPathStrc* pPath)
{
    if (pPath->nVelocityA0 == 0)
        pPath->nCollision68 = sub_0000000140264600(pPath->pRoom, pPath->nXPos, pPath->nYPos, pPath->nUnitSize, 0x7FFF);
    return pPath->nCollision68;
}
__forceinline int MISSILE_GetCurrentFrame(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->fCurrentFrame / 40.0f);
}
__forceinline const int& Min_140290A90(const int& a, const int& b)
{
    return a < b ? a : b;
}
__forceinline const int& Max_140290A90(const int& a, const int& b)
{
    return a > b ? a : b;
}
__forceinline int MinV(int a, int b) { return a < b ? a : b; }
__forceinline int MaxV(int a, int b) { return a > b ? a : b; }
__forceinline int Clamp1(int n, int lo, int hi) { return MinV(MaxV(n, lo), hi); }
__forceinline int Clamp2(int n, int lo, int hi) { return MaxV(n, lo) < hi ? MaxV(n, lo) : hi; }

__forceinline const int& Clamp3(const int& n, const int& lo, const int& hi) { return Min_140290A90(Max_140290A90(n, lo), hi); }
__forceinline short Clamp4(int n) { return (short)(Max_140290A90(n, -0x8000) < 0x7FFF ? Max_140290A90(n, -0x8000) : 0x7FFF); }
__forceinline void MISSILE_SetTotalFrames(D2UnitStrc* pMissile, const int& nFrames)
{
    const int nCopy = nFrames;
    if (pMissile->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return;
    pData->nTotalFrames = (short)(((nFrames) > (-0x8000) ? (nFrames) : (-0x8000)) >= 0x7FFF ? 0x7FFF : ((nFrames) > (-0x8000) ? (nFrames) : (-0x8000)));
}
__forceinline void MISSILE_SetCurrentFrame(D2UnitStrc* pMissile, int nFrame)
{
    if (pMissile->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return;
    pData->fCurrentFrame = (float)(nFrame * 40);
}
__forceinline void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    pPath->nTargetType = pTarget->dwUnitType;
    pPath->nTargetId = pTarget->dwUnitId;
}
__forceinline int Abs_140290A90(const int& n)
{
    return n < 0 ? -n : n;
}

// Sends a missile after a unit once it has run out of frames or hit something: 0 when it has a new way, 1 while it still flies, 2 when it's over.
// 0x0000000140290A90
int sub_0000000140290A90(D2UnitStrc* pMissile, D2UnitStrc* pTarget, void* pOwner)
{
    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pMissile)))
        return 2;
    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
    if (!pPath)
        return 2;
    const int nFlags = MISSILE_GetFlags(pMissile);
    const unsigned short nCollision = PATH_GetCollision(pPath);
    const bool bBlocked = !pOwner && (nCollision & 4) != 0;
    if ((nFlags & 4) == 0)
    {
        bool bRetarget = false;
        if (bBlocked)
            bRetarget = true;
        else if (MISSILE_GetCurrentFrame(pMissile) <= 0)
            bRetarget = true;
        if (bRetarget)
        {
            if (!pTarget)
                return 2;
            const int nWay = Min_140290A90(UNITS_GetDistanceToOtherUnit(pMissile, pTarget), 50) << 16;
            const int nSpeed = Abs_140290A90(pPath->nVelocityA0) << 4;
            if (!nSpeed)
                return 2;
            int nFrames = nWay / nSpeed; nFrames = Max_140290A90(1, nFrames);
            MISSILE_SetFlags(pMissile, 4);
            MISSILE_SetTotalFrames(pMissile, nFrames);
            MISSILE_SetCurrentFrame(pMissile, nFrames);
            PATH_SetTargetUnit(pPath, pTarget);
            sub_0000000140224420(pPath, pMissile, 0, 1);
            return 0;
        }
    }
    else
    {
        if (bBlocked)
            return 2;
        if (MISSILE_GetCurrentFrame(pMissile) <= 0)
            return 2;
    }
    return 1;
}
