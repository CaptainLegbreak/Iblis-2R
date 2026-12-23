#include "D2Assert.h"
#include <cstring>

extern "C" float ceilf(float);   // 0x00000001415A72F8

struct D2SeedStrc { unsigned nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wPad0, wX, wPad4, wY; char pad08[8]; unsigned short wTargetX, wTargetY; };
struct D2StaticPathStrc { char pad00[0x10]; D2CoordStrc tCoord; };
struct D2MissileHitInfoStrc { long long nData; bool bValid; unsigned char nPad09, nPad0A, nPad0B; int nValue; };
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkill;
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
    union
    {
        D2MissileDataStrc* pMissileData;
        struct D2PlayerDataStrc* pPlayerData;
    };
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0x48];
    StatList* pStatListEx;
    char pad90[0x48];
    struct D2GameStrc* pGame;
    char padE0[0x4C];
    int dwOwnerGUID;
    char pad130[0x8D];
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
    unsigned char nHeader;                  // 0x00
    unsigned int nUnknown01;                // 0x01
    int nSkill;                             // 0x05
    unsigned int nValue;                    // 0x09
    unsigned short nSourceArg;              // 0x0D
    unsigned char nUnitType;                // 0x0F
    unsigned int nUnitId;                   // 0x10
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
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
        return pUnit->dwClassId;
    return 0;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->fMilliseconds / 40.0f);
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline int* MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return &pData->nTargetX;
    }
    return nullptr;
}

inline int* MISSILE_GetTargetY(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
            return &pData->nTargetY;
    }
    return nullptr;
}

inline int MISSILE_GetValue3C(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nValue3C;
}

inline int MISSILE_GetValue38(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nValue38;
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


struct D2ClientStrc
{
    char pad000[0x2A0];
    int nAccountKey;
    char pad2A4[0x3B4];
    D2ClientStrc* pListNext;
};
struct D2PlayerDataStrc { char pad00[0xF0]; D2ClientStrc* pClient; };
struct D2GameStrc { char pad000[0x138]; D2ClientStrc* pClientList; };

struct sub_00000001403F9E50_Record;
sub_00000001403F9E50_Record* sub_00000001403F9E50(sub_00000001403F9E50_Record* pRecord);   // 0x00000001403F9E50

__forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

// Sends the missiles to every client in the game, five to a packet; the unit's own client last, with nSourceArg.
// 0x00000001403F97C0
void sub_00000001403F97C0(D2UnitStrc* pUnit, D2UnitStrc** ppMissiles, unsigned char nCount, D2UnitStrc* pSource, D2UnitStrc* pTarget, unsigned short nSourceArg)
{
    while (nCount)
    {
        unsigned char nBatch = nCount > 5 ? 5 : nCount;
        nCount -= nBatch;

        Packet_14035E560 tPacket;
        for (int i = 0; i < 5; ++i)
            sub_00000001403F9E50((sub_00000001403F9E50_Record*)&tPacket.aEntries[i]);
        memset(&tPacket.nSkill, 0, sizeof(tPacket) - 5);
        tPacket.nHeader = 0x73;
        tPacket.nUnknown01 = 0;
        tPacket.nSkill = MISSILE_GetSkill(*ppMissiles);
        tPacket.nValue = *ppMissiles ? (*ppMissiles)->dwOwnerGUID : 0xFFFFFFFF;
        tPacket.nEntries = nBatch;
        if (pUnit)
        {
            tPacket.nUnitType = pUnit->dwUnitType;
            tPacket.nUnitId = pUnit->dwUnitId;
        }
        else
        {
            tPacket.nUnitType = 6;
            tPacket.nUnitId = 0xFFFFFFFF;
        }

        MissilePacketBuilder_1403F9A50 tBuilder = { tPacket, nBatch, ppMissiles, pSource, pTarget };
        D2ClientStrc* pOwnClient = (pUnit && pUnit->dwUnitType == 0) ? pUnit->pPlayerData->pClient : nullptr;
        D2_ASSERT(pUnit);
        for (D2ClientStrc* pClient = pUnit->pGame->pClientList; pClient; pClient = pClient->pListNext)
        {
            if (!pOwnClient || pOwnClient->nAccountKey != pClient->nAccountKey)
                tBuilder((Owner_140408200*)pClient);
        }

        if (pOwnClient)
        {
            tPacket.nSourceArg = nSourceArg;
            tBuilder((Owner_140408200*)pOwnClient);
        }
    }
}
