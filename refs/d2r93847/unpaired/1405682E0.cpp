// Adapted from Iblis-Codex SKILLS_SrvDo075_GrimWard (1.14d, Source/D2Game/SKILLS/SkillBar.cpp) and D2MOO (MIT):
// plants the grim ward missile on a free spot by the targeted corpse (its kind picked by the corpse monster's size
// flags) and marks the corpse used.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    short wSrvMissileC;                              // +0x6C
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MonStatsTxt
{
    unsigned char pad0000[0x4C];
    short nMonStats2Id;                              // +0x4C
    unsigned char pad004E[0x1FC - 0x4E];
};

struct D2MonStats2Txt
{
    unsigned char pad0000[0x4];
    unsigned char nFlags[4];                         // +0x04
    unsigned char pad0008[0x128 - 0x8];
};

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template<class Row> struct TxtVector
{
    const Row* pData;                                // +0x00
    Size nSize;                                      // +0x08

    __forceinline const Row& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTables
{
    unsigned char pad0000[0xF58];
    TxtVector<D2MonStatsTxt> tMonStats;              // +0xF58
    unsigned char pad0F68[0x30];
    TxtVector<D2MonStats2Txt> tMonStats2;            // +0xF98
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x2C];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int SKILLS_IsFindItemCorpse(D2UnitStrc* pUnit);   // 0x000000014033A510
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pSpawnPoint, int nUnitSize, int nMask, int bOnlyCheckSpecialArea);   // 0x0000000140362F90
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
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
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

inline const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nId)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 154 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nId >= 0 && static_cast<Size>(nId) < pTables->tMonStats2.nSize);
    if (nId < 0 || static_cast<Size>(nId) >= pTables->tMonStats2.nSize)
    {
        return nullptr;
    }

    return &pTables->tMonStats2[nId];
}

inline const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecordFromMonsterId(unsigned char nDataSet, int nMonsterId)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
#line 169 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nMonsterId >= 0 && static_cast<Size>(nMonsterId) < pTables->tMonStats.nSize);
    if (nMonsterId < 0 || static_cast<Size>(nMonsterId) >= pTables->tMonStats.nSize)
    {
        return nullptr;
    }

    const int nMonStats2Id = pTables->tMonStats[nMonsterId].nMonStats2Id;
    return DATATBLS_GetMonStats2TxtRecord(nDataSet, nMonStats2Id);
}

// 0x00000001405682E0
int SKILLS_SrvDo075_GrimWard(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (!SKILLS_IsFindItemCorpse(pTarget))
    {
        return 0;
    }

    D2CoordStrc coords;
    coords.nX = UNITS_GetClientX(pTarget);
    coords.nY = UNITS_GetClientY(pTarget);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom)
    {
        return 0;
    }

    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, coords.nX, coords.nY);
    if (!pRoom)
    {
        return 0;
    }

    if (!COLLISION_FindFreeSpotWithStep(pRoom, &coords, 2, 0x1000, 1))
    {
        return 0;
    }

    if (UNITS_GetUnitType(pTarget) != 1)
    {
        return 0;
    }

    int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 782 "D2Game\\src\\Skills\\SkillBar.cpp"
    const D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecordFromMonsterId(pGame->nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    if (pMonStats2TxtRecord->nFlags[11 >> 3] & gdwBitMasks[11 & 7])
    {
        nMissileId = pSkillsTxtRecord->wSrvMissileC;
    }
    else if (pMonStats2TxtRecord->nFlags[10 >> 3] & gdwBitMasks[10 & 7])
    {
        nMissileId = pSkillsTxtRecord->wSrvMissileB;
    }

#line 795 "D2Game\\src\\Skills\\SkillBar.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 1;
    missileParams.nMissile = nMissileId;
    missileParams.pOwner = pUnit;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nX = coords.nX;
    missileParams.nY = coords.nY;
    sub_00000001405371A0(pGame, &missileParams);
    STATES_ToggleState(pTarget, 104, 1);
    STATES_ToggleState(pTarget, 118, 1);
    UNITROOM_RefreshUnit(pTarget);
    return 1;
}
