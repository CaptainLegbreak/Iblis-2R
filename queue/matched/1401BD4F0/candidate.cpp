#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;

struct Object_1401B5340;
struct D2PathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char pad08[0x08];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2MissileDataStrc
{
    char pad00[0x3C];
    unsigned int tWave;                  // 0x3C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int nMode;                              // 0x00C
    D2MissileDataStrc* pMissileData;        // 0x010
    char pad018[0x20];
    D2PathStrc* pPath;                      // 0x038
    char pad040[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    int dwOwnerGUID;                        // 0x12C
    char pad130[0x1BD - 0x130];
    uint8_t nVersion;                       // 0x1BD
};
struct Record_1401B7560
{
    char pad000[0x190];
    int nParamCalc[2];                      // 0x190
    char pad198[0x2EC - 0x198];
};
// What a client missile is made from.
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
    int nLoops;                             // 0x44
    char pad48[0x68 - 0x48];
    int castId;                            // 0x68
    char pad6C[0x98 - 0x6C];
};
struct D2DataTablesStrc
{
    char pad0000[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_00000001401B4790(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001401B4790
int sub_0000000140180A70(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140180A70
int sub_000000014028D240(uint8_t nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210

__forceinline uint8_t UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
__forceinline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticX;
    default:
        if (pUnit->pPath) return pUnit->pPath->wPosX; return 0;
    }
}
__forceinline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticY;
    default:
        if (!pUnit->pPath) return 0; return pUnit->pPath->wPosY;
    }
}
__forceinline int DATATBLS_GetMissileCount(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nMissilesTxtRecordCount;
}
__forceinline int SKILLS_Evaluate(uint8_t nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

// The four small numbers that a missile's own movement starts from.
struct MissileParams
{
    unsigned int dwFlags;                     // 0x00
    unsigned int nCount;                    // 0x04
    unsigned int nDelay;                    // 0x08
    unsigned int nHigh;                     // 0x0C
    unsigned int nLow;                      // 0x10

    MissileParams() : dwFlags(0), nCount(0), nDelay(0), nHigh(0), nLow(0) {}
};
__forceinline void MISSILE_SetParams(D2UnitStrc* pMissile, unsigned int tWave)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->tWave = tWave;
}
template <class T> inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
__forceinline void MISSILE_PackParams(D2UnitStrc* pMissile, const MissileParams& tParams)
{
    if (!pMissile)
        return;
    uint8_t aBytes[4];
    aBytes[0] = (uint8_t)tParams.dwFlags;
    aBytes[1] = (uint8_t)Min(tParams.nCount, 15u);
    aBytes[2] = (uint8_t)tParams.nDelay;
    aBytes[3] = (uint8_t)((tParams.nHigh & 0xF) << 4 | (tParams.nLow & 0xF));
    MISSILE_SetParams(pMissile, *(unsigned int*)aBytes);
}

// Sends the skill's missile from the unit to its target, with the count and the delay that the skill's formulas give.
// 0x00000001401BD4F0
int sub_00000001401BD4F0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (pUnit)
        pUnit->dwFlags |= 0x40;
    const uint8_t nVersion = UNITS_GetVersion(pUnit);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    const int nMissile = sub_00000001401B4790(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= DATATBLS_GetMissileCount(nVersion))
        return 0;
    int nCount;
    int nDelay;
    D2MissileStrc tMissile;
    {
    int nTargetX;
    int nTargetY;
    if (!sub_0000000140180A70(pUnit, &nTargetX, &nTargetY))
        return 0;
    nCount = SKILLS_Evaluate(nVersion, pUnit, pSkillsTxtRecord->nParamCalc[0], nSkillId, nSkillLevel);
    nDelay = SKILLS_Evaluate(nVersion, pUnit, pSkillsTxtRecord->nParamCalc[1], nSkillId, nSkillLevel);
    const int nX = UNITS_GetX(pUnit);
    const int nY = UNITS_GetY(pUnit);
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x21;
    tMissile.pOwner = pUnit;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nTargetX = nTargetX;
    tMissile.nTargetY = nTargetY;
    }
    tMissile.nSkill = nSkillId;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nMissile = nMissile;
    tMissile.castId = pUnit->dwOwnerGUID;
    if (nDelay > 0)
    {
        tMissile.nVelocity = 1;
        tMissile.dwFlags |= 4;
    }
    D2UnitStrc* pMissile = static_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&tMissile, 0));
    if (pMissile)
    {
        MissileParams tParams;
        tParams.dwFlags = 0;
        tParams.nCount = nCount;
        tParams.nDelay = nDelay;
        MISSILE_PackParams(pMissile, tParams);
    }
    return 1;
}
