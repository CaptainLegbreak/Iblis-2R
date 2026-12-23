#include "D2Assert.h"
#include <cstring>

struct D2UnitStrc;

struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C

    D2DrlgCoordsStrc() { memset(this, 0, sizeof(*this)); }
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x80
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char _unk0x00[0x28];
    D2SeedStrc tSeed;                       // 0x28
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

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DrlgCoordsStrc DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return D2DrlgCoordsStrc();
    }
    return pRoom->tCoords;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2CoordStrc GetRandomPosition(D2SeedStrc* pSeed, const D2DrlgCoordsStrc& tCoords)
{
    D2CoordStrc tPos;
    tPos.nX = tCoords.nSubtileX + SEED_RollLimitedRandomNumber(pSeed, tCoords.nSubtileWidth);
    tPos.nY = tCoords.nSubtileY + SEED_RollLimitedRandomNumber(pSeed, tCoords.nSubtileHeight);
    return tPos;
}

// Places up to three light missiles at free spots of a room (25 tries).
// After Iblis-Codex's VIEW_CreateDenOfEvilLight.
// 0x000000014010AC20
void VIEW_CreateDenOfEvilLight(D2ActiveRoomStrc* pRoom)
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        D2MissileStrc tMissile;
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 0x2003;
        tMissile.pOwner = pPlayer;
        tMissile.nSkill = 0;
        tMissile.nSkillLevel = 1;
        tMissile.nMissile = 0x11F;
        tMissile.nCastId = -1;
        D2DrlgCoordsStrc tCoords;
        tCoords = DUNGEON_GetRoomCoordinates(pRoom);
        int i = 0;
        for (int nCount = 0; nCount < 3; ++nCount, ++i)
        {
            if (i >= 25)
            {
                break;
            }
            D2CoordStrc tPos = GetRandomPosition(&pPlayer->tSeed, tCoords);
            tMissile.nX = tPos.nX;
            tMissile.nY = tPos.nY;
            if (!sub_00000001402AB0A0(pRoom, tPos.nX, tPos.nY, 5))
            {
                sub_00000001401316E0(&tMissile, 0);
            }
            else
            {
                --nCount;
            }
        }
    }
}
