// 0x000000014021EDC0  SKILLDESC_CreateBlazeMissile
// Adapted from Iblis-Codex SKILLDESC_CreateBlazeMissile (1.14d 0x004E3AB0); D2R keeps it in D2Client's SkillsSor.cpp,
// asserts the skill id, level and client missile ranges before testing them, reads the data set from the unit and
// the position through the CmnAccess.h client getters (as queue/matched/1401A9690 writes them).
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2DynamicPathStrc;
struct D2StatListStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x000[0x140];
    short wSrvMissile;                               // +0x140 (Codex: wCltMissileA; the tree names it from 0x1402B5F40)
    short wCltMissileB;                              // +0x142
    short wCltMissileC;                              // +0x144
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;                                    // +0x68
    unsigned char pad006C[0x2C];
};

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0
int sub_000000014021ED80(unsigned char nDataSet);   // 0x000000014021ED80
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x00000001401B7760

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return pSeed->nLowSeed;
}

static __forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
        {
            return SEED_RollRandomNumber(pSeed) % nMax;
        }
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}

// 0x000000014021EDC0
void SKILLDESC_CreateBlazeMissile(D2UnitStrc* pUnit)
{
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    if (!pPath || !sub_0000000140381810(pPath))
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 13);
    if (!pStatList)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const int nSkillId = STATLIST_GetStatValue(nDataSet, pStatList, 350, 0);
    int nSkillLevel = STATLIST_GetStatValue(nDataSet, pStatList, 351, 0);
#line 695 "D2Client\\src\\Skills\\SkillsSor.cpp"
    D2_ASSERT(nSkillId > 0 && nSkillId < sub_000000014021ED80(nDataSet));
    if (nSkillId <= 0 || nSkillId >= sub_000000014021ED80(nDataSet))
    {
        return;
    }

#line 700 "D2Client\\src\\Skills\\SkillsSor.cpp"
    D2_ASSERT(nSkillLevel > 0);
    if (nSkillLevel < 0)
    {
        nSkillLevel = 1;
    }

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxt)
    {
        return;
    }

    const int nCltMissile = pSkillsTxt->wSrvMissile;
#line 711 "D2Client\\src\\Skills\\SkillsSor.cpp"
    D2_ASSERT(nCltMissile >= 0 && nCltMissile < sub_00000001401B89A0_GetMissilesTxtCount(nDataSet));
    if (nCltMissile < 0 || nCltMissile >= sub_00000001401B89A0_GetMissilesTxtCount(nDataSet))
    {
        return;
    }

    if (sub_00000001402F0750(UNITS_GetRoom(pUnit)))
    {
        return;
    }

    const int nX = UNITS_GetClientX(pUnit);
    const int nY = UNITS_GetClientY(pUnit);

    D2MissileStrc tMissile = {};
    tMissile.dwFlags = 0x21;
    tMissile.pOwner = pUnit;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nSkill = nSkillId;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nMissile = pSkillsTxt->wSrvMissile;

    if (pSkillsTxt->wCltMissileB >= 0)
    {
        if (pSkillsTxt->wCltMissileC >= 0)
        {
            D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
            const unsigned int nRand = SEED_RollRandomNumber(pSeed);
            switch (nRand % 3)
            {
            case 0:
                tMissile.nMissile = pSkillsTxt->wCltMissileB;
                break;

            case 1:
                tMissile.nMissile = pSkillsTxt->wCltMissileC;
                break;
            }
        }
        else if (!SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), 2))
        {
            tMissile.nMissile = pSkillsTxt->wCltMissileB;
        }
    }

    sub_00000001401B7760_CreateMissile(&tMissile, 0);
}
