// Throws missile 0x178 from the unit a missile is aimed at, with the missile's own level and its range from missile
// 0x175's formula; the new missile keeps the old one's marker and lives 10 to 44 frames.
#include "D2Assert.h"
#include <cstring>

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticUnitPathStrc
{
    char _unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2MissileDataStrc
{
    char _unk0x00[0x0C];
    short nSkill;                           // 0x0C
    short nSkillLevel;                       // 0x0E
    char _unk0x10[0x30 - 0x10];
    int nData;                              // 0x30
    int nTargetY;                           // 0x34
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char _unk0x04[0x10 - 0x04];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x18[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x028
    char _unk0x30[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticUnitPathStrc* pStaticPath;      // 0x038
    };
    char _unk0x40[0x12C - 0x40];
    int dwOwnerGUID;                            // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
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
    char _unk0x48[0x14];                    // 0x48
    int nRange;                             // 0x5C
    char _unk0x60[0x08];                    // 0x60
    int castId;                             // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    int n78;                                // 0x78
    char _unk0x7C[0x10];                    // 0x7C
    bool b8C;                               // 0x8C
    int n90;                                // 0x90

    D2MissileStrc() : n78(0), b8C(false), n90(0) {}
};
struct D2MissilesTxt
{
    char _unk0x00[0xBC];
    unsigned int nRangeCalc;                // 0xBC
    char _unk0xC0[0x1CC - 0xC0];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x1120];
    D2MissilesTxt* pMissilesTxt;            // 0x1120
    unsigned long long nMissileRecords;     // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750

inline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nVersion, int nMissile)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nMissile < 0 || (unsigned long long)nMissile >= pDataTables->nMissileRecords)
        return nullptr;
    return &pDataTables->pMissilesTxt[nMissile];
}
inline int UNITS_GetX(D2UnitStrc* pUnit)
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
inline int UNITS_GetY(D2UnitStrc* pUnit)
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
inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == 3)
        return pMissile->pMissileData;
    return nullptr;
}
inline int MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return 0;
    if (!pMissile->pMissileData)
        return 0;
    return pMissile->pMissileData->nSkill;
}
inline int* MISSILE_GetDataField(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return &pMissile->pMissileData->nData;
    return nullptr;
}
inline int* MISSILE_GetTargetYField(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return &pMissile->pMissileData->nTargetY;
    return nullptr;
}
inline int MISSILE_GetDataValue(D2UnitStrc* pMissile)
{
    int* pValue = MISSILE_GetDataField(pMissile);
    if (!pValue)
        return 0;
    return *pValue;
}
inline void MISSILE_SetDataValue(D2UnitStrc* pMissile, int nValue)
{
    int* pValue = MISSILE_GetDataField(pMissile);
    if (pValue)
        *pValue = nValue;
}
inline void MISSILE_SetTargetY(D2UnitStrc* pMissile, int nValue)
{
    int* pValue = MISSILE_GetTargetYField(pMissile);
    if (pValue)
        *pValue = nValue;
}
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline int SEED_RollRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin);
}

// 0x0000000140107930
int sub_0000000140107930(D2UnitStrc* pUnit, void* pUnused)
{
    const unsigned char nVersion = UNITS_GetDataSet(pUnit);
    D2MissileStrc tMissile;
    D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(nVersion, 0x175);
    D2UnitStrc* pOwner = (D2UnitStrc*)sub_0000000140067500((Unit_140067500*)pUnit);
    if (pOwner)
    {
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 0x8005;
        tMissile.pOwner = pOwner;
        tMissile.nMissile = 0x178;
        tMissile.nSkill = MISSILE_GetSkill(pUnit);
        int nLevel;
        if (!pUnit || pUnit->dwUnitType != 3)
            nLevel = tMissile.nSkillLevel = 0;
        else if (!pUnit->pMissileData)
            nLevel = tMissile.nSkillLevel = 0;
        else
            nLevel = tMissile.nSkillLevel = pUnit->pMissileData->nSkillLevel;
        tMissile.castId = pUnit->dwOwnerGUID;
        tMissile.nVelocity = 0;
        tMissile.nRange = MISSILE_EvaluateMissileFormula(nVersion, nullptr, pOwner, pRecord->nRangeCalc, 0x175, nLevel);
        tMissile.nX = UNITS_GetX(pUnit);
        tMissile.nY = UNITS_GetY(pUnit);
        D2UnitStrc* pMissile = (D2UnitStrc*)MISSILE_CreateClientMissile(&tMissile, 0);
        if (pMissile)
        {
            MISSILE_SetDataValue(pMissile, MISSILE_GetDataValue(pUnit));
            const int nFrames = SEED_RollRange(&pUnit->tSeed, 10, 45);
            MISSILE_SetTargetY(pMissile, nFrames);
        }
    }
    return 1;
}
