// D2Game\src\Skills\SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo123_Volcano (1.14d 0x005C8080). D2R rolls the caster's seed inline and keeps
// the low byte, sets unit flag 0x40 through its setter, and queues the skill event through an inline helper.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include <cstring>

struct D2GameStrc;
struct D2MissileDataStrc;
struct D2MissileStrc;
struct D2SeedStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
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
    char unk0x44[0x24];
    int nCastId;                            // 0x68
    char unk0x6C[0x2C];
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2SkillUpdateStrc
{
    D2SkillUpdateStrc* pNext;               // 0x00
    unsigned char nHeader;                  // 0x08
    char unk0x09[0x7];
    unsigned char nRand;                    // 0x10
    char unk0x11[0x1];
    unsigned short wSkillId;                // 0x12
    unsigned short wSkillLevel;             // 0x14
    char unk0x16[0x2];
    int nUnitType;                          // 0x18
    int nUnitId;                            // 0x1C
    int nTargetType;                        // 0x20
    int nTargetId;                          // 0x24
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x4];
    int id;                           // 0x08
    char unk0x0C[0x4];
    D2MissileDataStrc* pMissileData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0xF4];
    unsigned int dwFlagEx;                   // 0x124
    char unk0x128[0x40];
    D2SkillUpdateStrc* pFirstUpdate;        // 0x168
    D2SkillUpdateStrc* pLastUpdate;         // 0x170
};

struct D2MissileDataStrc
{
    char unk0x00[0x30];
    int nStep;                              // 0x30
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
int sub_00000001403B65F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x00000001403B65F0
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*);   // 0x0000000140407790

struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0;   // 0x0000000141E156B0
struct _RTL_SRWLOCK { void* Ptr; };
extern _RTL_SRWLOCK g_0000000141E15748;   // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*);   // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

inline void UNITS_QueueSkillUpdate(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nX, int nY, unsigned char nRand)
{
    AcquireSRWLockExclusive(&g_0000000141E15748);
    D2SkillUpdateStrc* pUpdate = static_cast<D2SkillUpdateStrc*>(sub_0000000140BC8000(&g_0000000141E156B0));
    ReleaseSRWLockExclusive(&g_0000000141E15748);
    memset(pUpdate, 0, sizeof(*pUpdate));
    pUpdate->nHeader = 0xA3;
    pUpdate->nRand = nRand;
    pUpdate->wSkillId = static_cast<unsigned short>(nSkillId);
    pUpdate->wSkillLevel = static_cast<unsigned short>(nSkillLevel);
    pUpdate->nUnitType = pUnit->dwUnitType;
    pUpdate->nUnitId = pUnit->id;
    pUpdate->nX = nX;
    pUpdate->nY = nY;
    if (pTarget)
        pUpdate->nTargetType = pTarget->dwUnitType;
    pUpdate->nTargetId = pTarget ? pTarget->id : -1;
    if (!pUnit->pFirstUpdate)
        pUnit->pFirstUpdate = pUpdate;
    if (pUnit->pLastUpdate)
        pUnit->pLastUpdate->pNext = pUpdate;
    pUnit->pLastUpdate = pUpdate;
    sub_00000001402AA2B0(pUnit);
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlags = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlags | 0x40;
        else
           pUnit->dwFlagEx = dwFlags & ~0x40u;
    }
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

inline void MISSILE_SetStep(D2UnitStrc* pMissile, int nStep)
{
    if (pMissile->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pMissile->pMissileData;
        if (pData)
        {
            int* pStep = &pData->nStep;
            if (pStep)
                *pStep = nStep;
        }
    }
}

// 0x0000000140468F20
int sub_0000000140468F20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId))
    {
        return 0;
    }

    const int nMissileId = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    if (!sub_00000001403B65F0(pGame, pUnit, nMissileId))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const int nTargetX = nX;
    const int nTargetY = nY;
    const unsigned char nRand = (unsigned char)SEED_RollRandomNumber(UNITS_GetSeed(pUnit));

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 1;
    missileParams.pOwner = pUnit;
    missileParams.nX = nTargetX;
    missileParams.nY = nTargetY;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;

    D2UnitStrc* pMissile = Create(pGame, &missileParams);
    if (!pMissile)
    {
        return 0;
    }

    MISSILE_SetStep(pMissile, nRand);
    UNITS_QueueSkillUpdate(pUnit, nullptr, nSkillId, nSkillLevel, nTargetX, nTargetY, nRand);
    return 1;
}
