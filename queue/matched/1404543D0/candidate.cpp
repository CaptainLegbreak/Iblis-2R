// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2MissileWaveArgs
{
    unsigned char nUnk0;                    // 0x00
    unsigned char nCount;                   // 0x01
    unsigned char nSplit;                   // 0x02
    unsigned char nUnk3;                    // 0x03
};
struct D2MissileDataStrc
{
    char unk0x00[0x3C];
    D2MissileWaveArgs tWave;                // 0x3C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x4];
    int dwOwnerGUID;                        // 0x12C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x190];
    int dwCalc190;                          // 0x190
    int dwCalc2;                          // 0x194
};

struct D2DataTablesStrc
{
    char unk0x00[0x1160];
    int nMissileCount;                      // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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
    int nGfx;                               // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    char unk0x44[0x24];
    int castId;                             // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x0000000140407790
struct Record_1401B7560;
struct Object_1402019A0;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
__declspec(noalias) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750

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
            return pUnit->pDynamicPath->wPosX;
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
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}

inline void MISSILE_SetWaveArgs(D2UnitStrc* pMissile, const D2MissileWaveArgs& tWave)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->tWave = tWave;
}

// Warlock: fires the skill's missile at the target point. The first calculation is how often it may go on (up to 15),
// the second how often it splits; a missile that splits starts at speed 1.
// 0x00000001404543D0
int sub_00000001404543D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit);
    const D2SkillsTxt* pSkillsTxt = reinterpret_cast<const D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    const int nMissileId = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissileId < 0 || nMissileId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissileCount)
        return 0;
    int nTargetX;
    int nTargetY;
    if (!sub_00000001403B4750(pGame, pUnit, &nTargetX, &nTargetY))
        return 1;
    const int nCount = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwCalc190, nSkillId, nSkillLevel);
    const int nSplit = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwCalc2, nSkillId, nSkillLevel);
    const int nX = UNITS_GetXPosition(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nX = nX;
    tParams.nY = nY;
    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    tParams.nMissile = nMissileId;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.castId = pUnit->dwOwnerGUID;
    if (nSplit > 0)
    {
        tParams.nVelocity = 1;
        tParams.dwFlags |= 4;
    }
    D2UnitStrc* pMissile = Create(pGame, &tParams);
    if (pMissile)
    {
        D2MissileWaveArgs& tWave = reinterpret_cast<D2MissileWaveArgs&>(nTargetX);
        tWave.nUnk0 = 0;
        tWave.nCount = static_cast<unsigned char>(static_cast<unsigned int>(nCount) < 15 ? nCount : 15);
        tWave.nSplit = static_cast<unsigned char>(nSplit);
        tWave.nUnk3 = 0;
        MISSILE_SetWaveArgs(pMissile, tWave);
    }
    return 1;
}
