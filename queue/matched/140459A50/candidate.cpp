// Source/D2Game/Skills/SkillWar.cpp
// Missile and path field names and PATH signatures follow D2MOO (MIT); layout is x64.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2UnitStaticPathStrc;
struct D2FP32_16;
struct D2GameStrc;
struct D2MissileStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                // 0x106
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    char unk0x04[0x4];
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
    char unk0x44[0x54];
};

struct D2UnitStrc
{
    int dwUnitType;                // 0x00
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2UnitStaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                   // 0x124
};

struct D2FP32_16
{
    union
    {
        unsigned short wOffsetX;            // 0x00
        unsigned int dwPrecisionX;          // 0x00
        struct
        {
            char unk0x00_2[0x2];
            unsigned short wPosX;   // 0x02
        };
    };
    union
    {
        unsigned short wOffsetY;            // 0x04
        unsigned int dwPrecisionY;          // 0x04
        struct
        {
            char unk0x04_6[0x2];
            unsigned short wPosY;   // 0x06
        };
    };
};

struct D2DynamicPathStrc
{
    D2FP32_16 nCurrent;                     // 0x00
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    if (pUnit)
    {
        unsigned int dwFlags = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlags | 0x40;
        else
           pUnit->dwFlagEx = dwFlags & ~0x40u;
    }
}

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath)
{
    return hPath->nCurrent.wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* hPath)
{
    return hPath->nCurrent.wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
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
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140459A50
int sub_0000000140459A50_CreateSkillMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId))
        return 0;

    const int nMissile = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissile <= 0)
        return 0;

    int nTargetX;
    int nTargetY;
    if (!sub_00000001403B4750(pGame, pUnit, &nTargetX, &nTargetY))
        return 0;

    UNITS_SetUnitFlag40(pUnit, 1);

    D2MissileStrc tParams{};
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;

    tParams.nX = UNITS_GetXPosition(pUnit);
    tParams.nY = UNITS_GetYPosition(pUnit);
    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    if (!Create(pGame, &tParams))
        return 0;
    return 1;
}
