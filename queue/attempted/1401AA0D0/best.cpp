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

struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlag;               // 0x1A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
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
    int nCastId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

struct D2ClientGame_141E11688
{
    char _unk0x00[0x68];
    int nSkillUseCounter;                   // 0x68
};

extern D2ClientGame_141E11688* g_0000000141E11688;   // 0x0000000141E11688
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}

inline unsigned int CLIENT_GetNextCastId()
{
    // non-original: the pointer in a class of its own decides where it is loaded
    struct
    {
        D2ClientGame_141E11688* p;
    } tGame;
    tGame.p = g_0000000141E11688;
    if (!tGame.p)
    {
        return 0xFFFFFFFF;
    }
    const int nCastId = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nCastId;
    return nCastId;
}

// Throws two missiles in each of the four directions from a unit (missile 0xC3 only from unique monsters).
// After Iblis-Codex's NPCMENU_StateMissileBurst.
// 0x00000001401AA0D0
void NPCMENU_StateMissileBurst(D2UnitStrc* pUnit, int nMissile, int nSkillLevel)
{
    if (!nSkillLevel)
    {
        nSkillLevel = 1;
    }
    if (nMissile == 0xC3)
    {
        if (!pUnit || pUnit->dwUnitType != UNIT_MONSTER || !pUnit->pMonsterData || !(pUnit->pMonsterData->nTypeFlag & 0x100))
        {
            return;
        }
    }
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x21;
    tMissile.pOwner = pUnit;
    tMissile.nX = UNITS_GetXPosition(pUnit);
    tMissile.nY = UNITS_GetYPosition(pUnit);
    tMissile.nSkill = 0;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nCastId = CLIENT_GetNextCastId();
    tMissile.nMissile = nMissile;
    tMissile.nInitFunc = 1;
    for (unsigned long long nOffset = 0; nOffset < 16; nOffset += 4)
    {
        const int nUnitX = UNITS_GetXPosition(pUnit);
        const int nUnitY = UNITS_GetYPosition(pUnit);
        int aDirs[2][4] = { { 0, 1, 0, -1 }, { -1, 0, 1, 0 } };
        const int nX = nUnitX + *reinterpret_cast<const int*>(reinterpret_cast<const char*>(aDirs) + nOffset);
        const int nY = nUnitY + *reinterpret_cast<const int*>(reinterpret_cast<const char*>(aDirs + 1) + nOffset);
        for (int j = 0; j < 2; ++j)
        {
            tMissile.nInitArg = j;
            tMissile.nTargetX = nX;
            tMissile.nTargetY = nY;
            sub_00000001401316E0(&tMissile, 0);
        }
    }
}
