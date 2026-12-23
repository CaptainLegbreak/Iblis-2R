#include "D2Assert.h"

// The unit's path: a fixed one for objects, items and tiles, a moving one (which may be missing) for the rest.
struct Path
{
    unsigned short n00;                     // 0x00
    unsigned short x;                       // 0x02
    unsigned short n04;                     // 0x04
    unsigned short y;                       // 0x06
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int staticX;                            // 0x10
    int staticY;                            // 0x14
    char unk0x18[0x68];
    float fDirection;                       // 0x80
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x28];
    Path* pPath;                            // 0x38
    char unk0x40[0x48];
    StatList* stats;                        // 0x88
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline int PATH_GetX(const Path* pPath)
{
    D2_ASSERT(pPath);
    return pPath->x;
}
inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticX;
    default:
        if (pUnit->pPath)
            return PATH_GetX(pUnit->pPath);
        return 0;
    }
}
inline int PATH_GetY(const Path* pPath)
{
    D2_ASSERT(pPath);
    return pPath->y;
}
inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticY;
    default:
        if (pUnit->pPath)
            return PATH_GetY(pUnit->pPath);
        return 0;
    }
}

inline bool SUNIT_IsDead(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

struct D2GameStrc;
struct D2PartyExperienceStrc
{
    D2UnitStrc* pReference;                 // 0x00
    D2UnitStrc* apPlayers[8];               // 0x08
    int aLevels[8];                         // 0x48
    int nCount;                             // 0x68
    int nTotalLevel;                        // 0x6C
};

// Notes a living party member near enough to the reference unit to share its experience, with its level.
// 0x000000014039D1D0
void SUNITDMG_PartyCallback_ComputePartyExperience(D2GameStrc* pGame, D2UnitStrc* pUnit, D2PartyExperienceStrc* pData)
{
    if (SUNIT_IsDead(pUnit))
        return;
    if (pData->pReference)
    {
        const int nX = UNITS_GetX(pData->pReference);
        const int nY = UNITS_GetY(pData->pReference);
        if (!nX)
            return;
        const int nUnitX = UNITS_GetX(pUnit);
        const int nUnitY = UNITS_GetY(pUnit);
        if (!nUnitX)
            return;
        const int nDx = nX - nUnitX;
        const int nDy = nY - nUnitY;
        if ((unsigned int)(nDx * nDx + nDy * nDy) > 6400)
            return;
    }
    D2_ASSERT(pData->nCount < 8);
    pData->apPlayers[pData->nCount] = pUnit;
    pData->aLevels[pData->nCount] = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    pData->nTotalLevel += pData->aLevels[pData->nCount];
    ++pData->nCount;
}
