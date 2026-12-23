#include "D2Assert.h"
#include <cstring>

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x48 - 0x08];
    unsigned int dwFlags;               // 0x48
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x68 - 0x40];
    short nAnimationSpeed;                  // 0x68
    char _unk0x6A[0x12C - 0x6A];
    int dwOwnerGUID;                        // 0x12C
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
    int nLoops;                             // 0x44
    char _unk0x48[0x20];                    // 0x48
    int castId;                             // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

struct Registry_14028B4C0;

int sub_00000001401B7730(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001401B7730
D2UnitStrc* sub_00000001401B7840(D2UnitStrc* pUnit, int nMissile, int nSkill, int nLevel, int nCastId);   // 0x00000001401B7840
D2UnitStrc* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

struct UnitEvent_1401FFB60
{
    D2UnitStrc* pUnit;                      // 0x00
};

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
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

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    return pUnit->pDynamicPath;
}

inline void PATH_SetRotateFlag(D2DynamicPathStrc* pPath, int bReset)
{
    if (pPath)
    {
        if (!bReset)
        {
            pPath->dwFlags |= 0x40;
        }
        else
        {
            pPath->dwFlags &= ~0x40;
        }
    }
}

__forceinline void UNITS_SetAnimationSpeed(D2UnitStrc* pUnit, int nSpeed)
{
    const int nPositive = nSpeed > 0 ? nSpeed : 0;
    const int nMax = 0x7FFF;
    int nValue = nMax;
    if (nPositive < nMax)
    {
        nValue = nPositive;
    }
    pUnit->nAnimationSpeed = static_cast<short>(nValue);
    Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
    UnitEvent_1401FFB60 tEvent = { pUnit };
    sub_00000001400780C0(reinterpret_cast<char*>(pRegistry) + 0x168, &tEvent);
}

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return -1;
    }
    return pUnit->dwOwnerGUID;
}

// Throws nCount missiles from a unit at its target, the first one straight at it when bFirst is set.
// After Iblis-Codex's SKILLDESC_CreateMissileVolley.
// 0x00000001401FFB60
int SKILLDESC_CreateMissileVolley(D2UnitStrc* pUnit, int nCount, int nMissile, int nSkill, int nLevel, int nSpeed, int bFirst, int bClearPathFlag)
{
    int nTargetX;
    int nTargetY;
    if (!sub_00000001401B7730(pUnit, &nTargetX, &nTargetY))
    {
        return 0;
    }

    if (bFirst)
    {
        --nCount;
        D2UnitStrc* pMissile = sub_00000001401B7840(pUnit, nMissile, nSkill, nLevel, UNITS_GetCastId(pUnit));
        if (pMissile)
        {
            if (bClearPathFlag)
            {
                PATH_SetRotateFlag(UNITS_GetDynamicPath(pMissile), 0);
            }
            UNITS_SetAnimationSpeed(pMissile, nSpeed);
        }
    }

    D2MissileStrc tRequest;
    memset(&tRequest, 0, sizeof(tRequest));
    tRequest.dwFlags = 0x21;
    tRequest.pOwner = pUnit;
    tRequest.nX = UNITS_GetXPosition(pUnit);
    tRequest.nY = UNITS_GetYPosition(pUnit);
    tRequest.nTargetX = nTargetX;
    tRequest.nTargetY = nTargetY;
    tRequest.nSkill = nSkill;
    tRequest.nSkillLevel = nLevel;
    tRequest.nMissile = nMissile;
    tRequest.nInitFunc = 1;
    if (bClearPathFlag)
    {
        tRequest.dwFlags |= 0x2000;
    }

    for (int i = 0; i < nCount; ++i)
    {
        tRequest.nInitArg = i;
        D2UnitStrc* pMissile = sub_00000001401316E0(&tRequest, 0);
        if (pMissile)
        {
            if (bClearPathFlag)
            {
                PATH_SetRotateFlag(UNITS_GetDynamicPath(pMissile), 0);
            }
            UNITS_SetAnimationSpeed(pMissile, nSpeed);
        }
    }
    return 1;
}
