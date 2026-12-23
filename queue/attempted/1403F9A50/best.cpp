#include "D2Assert.h"
#include <cstring>

extern "C" float ceilf(float);

struct D2SeedStrc { unsigned nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wPad0, wX, wPad4, wY; char pad08[8]; unsigned short wTargetX, wTargetY; };
struct D2StaticPathStrc { char pad00[0x10]; D2CoordStrc tCoord; };
struct D2MissileHitInfoStrc { char aData[8]; bool bValid; char pad09[7]; };
struct D2MissileDataStrc
{
    char pad00[0xE];
    short nSkillLevel;
    char pad10[4];
    float fMilliseconds;
    char pad18[0x18];
    int nTargetX;
    int nTargetY;
    int nValue38;
    int nValue3C;
    char pad40[0x10];
    D2MissileHitInfoStrc tHitInfo;
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int dwAnimMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0x48];
    StatList* pStatListEx;
    char pad90[0x12D];
    unsigned char nVersion;
};

#pragma pack(push, 1)
struct Entry_14035E560
{
    unsigned int nUnitId;                   // 0x00
    unsigned int nSourceId;                 // 0x04
    unsigned char nSourceType;              // 0x08
    unsigned int nTargetId;                 // 0x09
    unsigned char nTargetType;              // 0x0D
    int nX;                                 // 0x0E
    int nY;                                 // 0x12
    char nOffsetX;                          // 0x16
    char nOffsetY;                          // 0x17
    unsigned short nClassId;                // 0x18
    unsigned short nFrames;                 // 0x1A
    unsigned char nSkillLevel;              // 0x1C
    unsigned char nStat;                    // 0x1D
    int nTargetX;                           // 0x1E
    int nTargetY;                           // 0x22
    int nValue3C;                           // 0x26
    unsigned char nValue38;                 // 0x2A
    D2SeedStrc tSeed;                       // 0x2B
    D2MissileHitInfoStrc tHitInfo;          // 0x33
};

struct Packet_14035E560
{
    char aHeader[0x09];                     // 0x00
    unsigned int nValue;                    // 0x09
    char aUnknown0D[0x14 - 0x0D];
    unsigned char nEntries;                 // 0x14
    Entry_14035E560 aEntries[5];            // 0x15
};
#pragma pack(pop)

struct Owner_140408200;
struct Target_14035EB80;

bool sub_0000000140408200(Owner_140408200* pOwner, D2UnitStrc* pUnit);   // 0x0000000140408200
void sub_000000014035E560(Target_14035EB80* pTarget, const Packet_14035E560* pSource);   // 0x000000014035E560
int sub_000000014027DAD0(D2UnitStrc* pUnit);   // 0x000000014027DAD0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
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
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

inline int UNITS_GetTargetX(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath->wTargetX;
}

inline int UNITS_GetTargetY(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath->wTargetY;
}

inline unsigned UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwUnitId;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

inline int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
        return pUnit->dwClassId;
    return 0;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return (int)ceilf(pData->fMilliseconds / 40.0f);
    }
    return 0;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return pData->nSkillLevel;
    }
    return 0;
}

inline int* MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nTargetX;
    return nullptr;
}

inline int* MISSILE_GetTargetY(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nTargetY;
    return nullptr;
}

inline int MISSILE_GetValue3C(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return pUnit->pMissileData->nValue3C;
    return 0;
}

inline int MISSILE_GetValue38(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return pUnit->pMissileData->nValue38;
    return 0;
}

inline D2MissileHitInfoStrc* MISSILE_GetHitInfo(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData && pUnit->pMissileData->tHitInfo.bValid)
        return &pUnit->pMissileData->tHitInfo;
    return nullptr;
}

inline int STATLIST_GetUnitStatUnsigned(D2UnitStrc* pUnit, int nStatId, int nLayer)
{
    StatList* pStatList = pUnit->pStatListEx;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | (nLayer & 0xFFFF), pRecord);
}

struct MissilePacketBuilder_1403F9A50
{
    Packet_14035E560& rPacket;
    unsigned char& rnCount;
    D2UnitStrc**& rppMissiles;
    D2UnitStrc*& rpSource;
    D2UnitStrc*& rpTarget;

    void operator()(Owner_140408200* pClient) const;
};

// Fills one packet entry per missile the client's rooms can see, then sends the packet to the client.
// 0x00000001403F9A50
void MissilePacketBuilder_1403F9A50::operator()(Owner_140408200* pClient) const
{
    memset(rPacket.aEntries, 0, sizeof(rPacket.aEntries));
    for (int i = 0; i < rnCount; ++i)
    {
        D2UnitStrc* pMissile = rppMissiles[i];
        if (!sub_0000000140408200(pClient, pMissile))
            continue;

        Entry_14035E560& tEntry = rPacket.aEntries[i];
        tEntry.nClassId = MISSILE_GetClassId(pMissile);
        tEntry.nUnitId = UNITS_GetUnitId(pMissile);
        tEntry.nX = UNITS_GetX(pMissile);
        tEntry.nY = UNITS_GetY(pMissile);
        tEntry.nOffsetX = UNITS_GetTargetX(pMissile) - tEntry.nX;
        tEntry.nOffsetY = UNITS_GetTargetY(pMissile) - tEntry.nY;
        if (rpSource && UNITS_GetX(rpSource) == UNITS_GetTargetX(pMissile) && UNITS_GetY(rpSource) == sub_000000014027DAD0(pMissile))
        {
            tEntry.nSourceId = UNITS_GetUnitId(rpSource);
            tEntry.nSourceType = UNITS_GetUnitType(rpSource);
        }
        else
        {
            tEntry.nSourceId = 0xFFFFFFFF;
            tEntry.nSourceType = 6;
        }
        tEntry.nTargetId = UNITS_GetUnitId(rpTarget);
        tEntry.nTargetType = UNITS_GetUnitType(rpTarget);
        tEntry.nFrames = MISSILE_GetCurrentFrame(pMissile);
        tEntry.nSkillLevel = MISSILE_GetLevel(pMissile);
        tEntry.nStat = STATLIST_GetUnitStatUnsigned(pMissile, 328, 0);
        if (int* pTargetX = MISSILE_GetTargetX(pMissile))
            tEntry.nTargetX = *pTargetX;
        if (int* pTargetY = MISSILE_GetTargetY(pMissile))
            tEntry.nTargetY = *pTargetY;
        tEntry.nValue3C = MISSILE_GetValue3C(pMissile);
        tEntry.nValue38 = MISSILE_GetValue38(pMissile);
        tEntry.tSeed = pMissile->pSeed;
        if (D2MissileHitInfoStrc* pHitInfo = MISSILE_GetHitInfo(pMissile))
            tEntry.tHitInfo = *pHitInfo;
    }
    sub_000000014035E560(reinterpret_cast<Target_14035EB80*>(pClient), &rPacket);
}
