#include "D2Assert.h"

struct sub_0000000140087B30_State;
struct D2DynamicPathStrc
{
    unsigned short nFractX;                 // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFractY;                 // 0x04
    unsigned short nY;                      // 0x06
    char _unk0x08[0x8];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2MissileDataStrc
{
    char _unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x2];
    float flCurrentFrame;                   // 0x14
    int nElapsed;                           // 0x18
    char _unk0x1C[0x30 - 0x1C];
    bool bShaken;                           // 0x30
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char _unk0x00C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x028
    char _unk0x030[0x38 - 0x30];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char _unk0x040[0x5C - 0x40];
    int nCurrentFramePrecise;                             // 0x05C
    int nPreviousFramePrecise;                     // 0x060
    int nFrameCountPrecise;                       // 0x064
    short nAnimationSpeed;                       // 0x068
    char _unk0x06A[0x128 - 0x6A];
    unsigned int secondaryFlags;                  // 0x128
};

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

struct Unit;
struct Unit_140067500;
struct Setting_0000000140093760;
struct sub_00000001407B2D20_Pipe;
struct Settings_077F30;
struct Clock_14010C620
{
    char _unk0x00[0x8];
    unsigned int nTick;                     // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_0000000141DEB1AC;   // 0x0000000141DEB1AC
extern int g_0000000141DEAD84;   // 0x0000000141DEAD84
extern int g_0000000141DEAD80;   // 0x0000000141DEAD80
extern unsigned g_0000000141DEAD8C;   // 0x0000000141DEAD8C
extern int g_0000000141DEAD54;   // 0x0000000141DEAD54

Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
// iblis: differs the same object, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140246AF0(Unit* pUnit, Unit* pOther);   // 0x0000000140246AF0
Setting_0000000140093760* sub_00000001400988D0();   // 0x00000001400988D0
void sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
void sub_000000014010B8F0(D2UnitStrc* pMissile, int nX, int nY);   // 0x000000014010B8F0
extern "C" float ceilf(float);   // 0x0000000141518C38
void sub_000000014010F610(D2UnitStrc* pUnit);   // 0x000000014010F610
// iblis: differs the same object, seen through the types this unit names

inline D2UnitStrc* GetOwner(D2UnitStrc* pUnit)
{
    return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pUnit)));
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    int nLevelId;
    if (!pRoom)
        nLevelId = 0;
    else
        nLevelId = pRoom->data->pLevel->nLevelId;
    return nLevelId;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag, bool bSet)
{
    if (pUnit)
    {
        if (bSet)
            pUnit->secondaryFlags |= dwFlag;
        else
            pUnit->secondaryFlags &= ~dwFlag;
    }
}

// Moves the unit's animation on by the time that passed and marks it while its last frame shows.
inline void UNITS_UpdateFrame(D2UnitStrc* pUnit, float fDelta)
{
    pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
    pUnit->nCurrentFramePrecise += static_cast<unsigned int>(pUnit->nAnimationSpeed * fDelta);
    UNITS_SetFlagEx(pUnit, 0x8000000, pUnit->nCurrentFramePrecise + pUnit->nAnimationSpeed >= pUnit->nFrameCountPrecise);
    if (pUnit->nCurrentFramePrecise >= pUnit->nFrameCountPrecise)
        pUnit->nCurrentFramePrecise %= pUnit->nFrameCountPrecise;
}

inline bool* MISSILE_GetShaken(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->bShaken;
    return nullptr;
}
inline bool MISSILE_IsShaken(D2UnitStrc* pUnit)
{
    bool* pShaken = MISSILE_GetShaken(pUnit);
    return pShaken ? *pShaken : false;
}
inline void MISSILE_SetShaken(D2UnitStrc* pUnit, bool bShaken)
{
    bool* pShaken = MISSILE_GetShaken(pUnit);
    if (pShaken)
        *pShaken = bShaken;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline unsigned int RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// The camera shake, unless the player turned it off.
inline void SCMD_StartTimedEffect(int nEffect, int nIn, int nHold, int nOut)
{
    using Query = int (*)(sub_00000001407B2D20_Pipe*);
    if (reinterpret_cast<Query>(&sub_00000001407B2D20)(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_00000001400988D0())))
    {
        g_0000000141DEB1AC = nIn;
        g_0000000141DEAD84 = nHold;
        g_0000000141DEAD80 = nOut;
        g_0000000141DEAD8C = reinterpret_cast<Clock_14010C620*>(g_0000000141D22448)->nTick;
        g_0000000141DEAD54 = nEffect;
    }
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2MissileDataStrc* MissileData(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}
inline void SetElapsed(D2UnitStrc* pUnit, int nElapsed)
{
    D2MissileDataStrc* pData = MissileData(pUnit);
    if (pData)
        pData->nElapsed = nElapsed;
}
inline int Remaining(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTotalFrames - (int)ceilf(pData->flCurrentFrame / 40.0f);
}

// Baal's storm: rides its owner in the Throne of Destruction and the Worldstone Chamber, shakes the camera now and then
// and throws bolts around itself (Iblis-Codex MISSILE_CltDoBaalStorm).
// 0x000000014010C620
void MISSILE_CltDoBaalStorm(D2UnitStrc* pMissile, float fDelta)
{
    D2UnitStrc* pOwner = GetOwner(pMissile);
    int bInRange = 0;
    int nLevelId = 0;
    if (pOwner)
        nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOwner));
    switch (nLevelId)
    {
    case 131:   // Throne of Destruction
    case 132:   // the Worldstone Chamber
        bInRange = 1;
        break;
    }
    if (!pOwner || !bInRange)
    {
        sub_000000014010F610(pMissile);
        return;
    }

    sub_0000000140246AF0(reinterpret_cast<Unit*>(pMissile), reinterpret_cast<Unit*>(pOwner));
    UNITS_UpdateFrame(pMissile, fDelta);

    if (!MISSILE_IsShaken(pMissile) || !(SEED_RollRandomNumber(&pMissile->tSeed) & 0x3F))
    {
        SCMD_StartTimedEffect(6, 2000, 3000, 2000);
        MISSILE_SetShaken(pMissile, true);
    }

    if (!RollLimited(&pMissile->tSeed, 10))
    {
        const unsigned int nRollX = SEED_RollRandomNumber(&pMissile->tSeed) % 60;
        const unsigned int nRollY = SEED_RollRandomNumber(&pMissile->tSeed) % 60;
        const int nX = UNITS_GetXPosition(pMissile) + nRollX - 30;
        const int nY = UNITS_GetYPosition(pMissile) + nRollY - 30;
        sub_000000014010B8F0(pMissile, nX, nY);
    }
    SetElapsed(pMissile, Remaining(pMissile));
}
