#include <intrin.h>
#include "D2Assert.h"

#pragma intrinsic(_rotl, _rotr)

struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
        void* pPath;                                   // +0x38
    };
};

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) { return hPath->wPosX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) { return hPath->wPosY; }

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

struct Settings_077F30
{
    char _unk0x00[0x6C];
    unsigned char n6C;                                 // +0x6C
};

struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
bool sub_00000001400D7310(Registry_1400D4F90* pRegistry, int nPlayer);   // 0x00000001400D7310
void sub_0000000140149F80(unsigned char nMode, unsigned short nX, unsigned short nY, void* pPath, bool bFlag);   // 0x0000000140149F80

extern int g_0000000141E14918;   // 0x0000000141E14918
// iblis: differs this function reads it with a 32-bit load and tests it as an int
extern void* g_0000000141E14910;   // 0x0000000141E14910
// iblis: differs this function reads it with a 32-bit load and tests it as an int
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EC15F4;   // 0x0000000141EC15F4
extern int g_0000000141EC164C;   // 0x0000000141EC164C
extern int g_0000000141EC1670;   // 0x0000000141EC1670

struct ModeFlags
{
    bool bLow;
    bool bHigh;
};


static __forceinline unsigned int Unscramble(volatile unsigned int& nScrambled)
{
    return _rotr(_rotl(nScrambled ^ 0xBAF70638, 3), 14) - 0x3F35B01B;
}

static __forceinline unsigned int GetMode(ModeFlags tFlags)
{
    if (tFlags.bHigh)
    {
        volatile unsigned int nScrambled = 0x1777F7C1;
        return Unscramble(nScrambled);
    }
    volatile unsigned int nScrambled = 0x1777E7C1;
    return Unscramble(nScrambled);
}

// Sends the unit's position, path and a mode (1 or 3, kept scrambled on the stack) to 0x140149F80 unless gated off.
// 0x00000001400EEDA0
void sub_00000001400EEDA0(D2UnitStrc* pUnit)
{
    if (g_0000000141E14918 ? g_0000000141E14918 : (*(int*)&g_0000000141E14910))
        return;
    if (g_0000000141E11688->n6C)
        return;

    sub_00000001400D7310(sub_00000001400D4F90(), g_PlayerIndex);

    ModeFlags tFlags = {};
    if (g_0000000141EC15F4)
        tFlags.bHigh = true;
    if (g_0000000141EC1670 && (g_0000000141EBE4B7 || !g_0000000141EBE5C7))
        tFlags.bHigh = true;
    if (g_0000000141EC164C)
        tFlags.bLow = true;

    unsigned int nMode = GetMode(tFlags);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    void* pPath = pUnit->pPath;
    sub_0000000140149F80((unsigned char)nMode, (unsigned short)UNITS_GetXPosition(pUnit), (unsigned short)UNITS_GetYPosition(pUnit), pPath, false);
}
