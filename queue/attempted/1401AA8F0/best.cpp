#include "D2Assert.h"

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

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];                     // 0x00
    Style_140377340 tStyle;                 // 0x14
    char aRest[0x3C - 0x1C];                // 0x1C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    unsigned char nFlags;                   // 0x30
    char _unk0x31[0x78 - 0x31];
    Block_140377340 tBlock;                 // 0x78
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x0C - 0x08];
    int dwAnimMode;                         // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x5C - 0x40];
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    char _unk0x64[0x1BD - 0x64];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_14006CAE0
{
    char _unk0x00[0x90];
    short wAiParam[3];                      // 0x90
};

struct D2ClientGame_141E11688
{
    char _unk0x00[0x68];
    int nSkillUseCounter;                   // 0x68
};

extern D2ClientGame_141E11688* g_0000000141E11688;   // 0x0000000141E11688
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Style_140377340 sub_0000000140083210();   // 0x0000000140083210
D2UnitStrc* sub_0000000140132810(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nLevel, int nCastId, int nArg8, int nArg9);   // 0x0000000140132810

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

__forceinline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return -1;
    }
    return static_cast<short>(pUnit->dwClassId);
}

inline Style_140377340 UNITS_GetStyle(D2UnitStrc* pUnit)
{
    Style_140377340 tStyle = sub_0000000140083210();
    D2_ASSERT(pUnit);
    if (pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData && (pUnit->pMonsterData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pMonsterData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

inline bool UNITS_ReachedFrame(D2UnitStrc* pUnit, int nFrame)
{
    return (pUnit->nPreviousFramePrecise >> 8) < nFrame && (pUnit->nCurrentFramePrecise >> 8) >= nFrame;
}

// non-original: the pointer in a class of its own decides where it is loaded
inline unsigned int CLIENT_GetNextCastId()
{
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

// At a neutral monster's fourth frame: throws its effects, more of them in the higher difficulties.
// After Iblis-Codex's NPCMENU_StateMonOverlay.
// 0x00000001401AA8F0
void NPCMENU_StateMonOverlay(D2UnitStrc* pUnit)
{
    Record_14006CAE0* pMonStats = sub_000000014006CAE0(UNITS_GetDataSet(pUnit), UNITS_GetClassId(pUnit));
    const short nLevel = pMonStats->wAiParam[UNITS_GetStyle(pUnit).nFirst];
    if (pUnit->dwAnimMode)
    {
        return;
    }
    if (!UNITS_ReachedFrame(pUnit, 4))
    {
        return;
    }

    const int nCastId = CLIENT_GetNextCastId();
    if (nLevel == 1)
    {
        sub_0000000140132810(pUnit, 0x1AB, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, 1, nCastId, 0, 0);
    }
    else if (nLevel > 1)
    {
        sub_0000000140132810(pUnit, 0x1AC, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, 1, nCastId, 0, 0);
    }
    sub_0000000140132810(pUnit, 0x1AA, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, 1, nCastId, 0, 0);
}
