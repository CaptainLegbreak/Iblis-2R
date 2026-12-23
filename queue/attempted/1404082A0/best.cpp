// Tells a client about a missile: one packet of the unit-creation kind, with a single entry.
#include <cstring>
#include "D2Assert.h"

#pragma pack(push, 1)
struct UnitRef_1404082A0
{
    int nUnitId;                            // 0x00
    unsigned char nUnitType;                // 0x04
};
struct OwnerId_1404082A0
{
    unsigned long long nId;                 // 0x00
    unsigned char bValid;                   // 0x08
    char unk09[3];
    int nValue;                             // 0x0C
};
struct Entry_14035E560
{
    int nMissileGUID;                       // 0x00
    UnitRef_1404082A0 tTarget;              // 0x04
    UnitRef_1404082A0 tSource;              // 0x09
    int nX;                                 // 0x0E
    int nY;                                 // 0x12
    signed char nFirstX;                    // 0x16
    signed char nFirstY;                    // 0x17
    unsigned short nMissileId;              // 0x18
    short nCurrentFrame;                    // 0x1A
    unsigned char nField1C;                 // 0x1C
    unsigned char nPierce;                  // 0x1D
    int nField1E;                           // 0x1E
    int nField22;                           // 0x22
    int nField26;                           // 0x26
    unsigned char nField2A;                 // 0x2A
    int nSeedLow;                           // 0x2B
    int nSeedHigh;                          // 0x2F
    OwnerId_1404082A0 tOwnerId;             // 0x33

    Entry_14035E560();   // 0x00000001403F9E50
};
struct Packet_14035E560
{
    unsigned char nHeader;                  // 0x00
    int nField01;                           // 0x01
    int nLevel;                             // 0x05
    int nField09;                           // 0x09
    char unk0D[2];                          // 0x0D
    unsigned char nOwnerType;               // 0x0F
    int nOwnerGUID;                         // 0x10
    unsigned char nEntries;                 // 0x14
    Entry_14035E560 aEntries[5];            // 0x15
};
#pragma pack(pop)

struct StatListEx;
struct StatRecord_1400F94C0;
struct D2MissileDataStrc
{
    char unk00[0x0C];
    short nLevel;                           // 0x0C
    unsigned char nField0E;                 // 0x0E
    char unk0F[5];
    float fCurrentFrame;                    // 0x14
    char unk18[0x18];
    int nField30;                           // 0x30
    int nField34;                           // 0x34
    unsigned char nField38;                 // 0x38
    char unk39[3];
    int nField3C;                           // 0x3C
    char unk40[0x10];
    OwnerId_1404082A0 tOwnerId;             // 0x50
};
struct D2DynamicPathStrc
{
    char unk00[2];
    unsigned short nX;                      // 0x02
    char unk04[2];
    unsigned short nY;                      // 0x06
    char unk08[8];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk00C[4];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk018[0x10];
    int nSeedLow;                           // 0x028
    int nSeedHigh;                          // 0x02C
    char unk030[8];
    D2DynamicPathStrc* pPath;               // 0x038
    char unk040[0x48];
    StatListEx* pStatList;                  // 0x088
    char unk090[0x58];
    int dwOwnerType;                        // 0x0E8
    int dwOwnerGUID;                        // 0x0EC
    char unk0F0[0x38];
    unsigned int dwFlagEx;                  // 0x128
    int nField12C;                          // 0x12C
    char unk130[0x84];
    unsigned char nField1B4;                // 0x1B4
    char unk1B5[8];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc
{
    char unk000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2MissilesTxt
{
    char unk00[0x24];
    unsigned char nMissileFlags;            // 0x24
};
struct Target_14035EB80;

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
D2MissilesTxt* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_000000014027DA70(D2UnitStrc* pUnit);   // 0x000000014027DA70
int sub_000000014027DAD0(D2UnitStrc* pUnit);   // 0x000000014027DAD0
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatListEx* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
void sub_000000014035E560(Target_14035EB80* pTarget, const Packet_14035E560* pSource);   // 0x000000014035E560
extern "C" float ceilf(float);   // 0x00000001415A72F8

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}
inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return 0;
    if (pUnit->pMissileData)
        return pUnit->pMissileData->nLevel;
    return 0;
}
inline int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return 0;
    return pUnit->dwClassId;
}
inline bool UNITS_HasStaticPathX(int nType)
{
    switch (nType)
    {
    case 2:
    case 4:
    case 5:
        return true;
    }
    return false;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    if (UNITS_HasStaticPathX(pUnit->dwUnitType))
        return pUnit->pPath->nStaticX;
    return pUnit->pPath ? pUnit->pPath->nX : 0;
}
inline bool UNITS_HasStaticPathY(int nType)
{
    switch (nType)
    {
    case 2:
    case 4:
    case 5:
        return true;
    }
    return false;
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    if (!UNITS_HasStaticPathY(pUnit->dwUnitType))
        return pUnit->pPath ? pUnit->pPath->nY : 0;
    return pUnit->pPath->nStaticY;
}
inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    D2MissileDataStrc* pData = pUnit->dwUnitType == 3 ? pUnit->pMissileData : nullptr;
    if (!pData)
        return 0;
    return (int)ceilf(pData->fCurrentFrame / 40.0f);
}
inline unsigned char MISSILE_GetField0E(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return 0;
    if (pUnit->pMissileData)
        return pUnit->pMissileData->nField0E;
    return 0;
}
inline int* MISSILE_GetField30(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    if (!pUnit->pMissileData)
        return nullptr;
    return &pUnit->pMissileData->nField30;
}
inline int* MISSILE_GetField34(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    if (!pUnit->pMissileData)
        return nullptr;
    return &pUnit->pMissileData->nField34;
}
inline int MISSILE_GetField3C(D2UnitStrc* pUnit)
{
    D2MissileDataStrc* pData = pUnit->dwUnitType == 3 ? pUnit->pMissileData : nullptr;
    return pData ? pData->nField3C : 0;
}
inline unsigned char MISSILE_GetField38(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return 0;
    if (!pUnit->pMissileData)
        return 0;
    return pUnit->pMissileData->nField38;
}
inline OwnerId_1404082A0* MISSILE_GetOwnerId(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 3)
        return nullptr;
    if (!pUnit->pMissileData || !pUnit->pMissileData->tOwnerId.bValid)
        return nullptr;
    return &pUnit->pMissileData->tOwnerId;
}
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatListEx* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) + nLayer, pRecord);
}

inline void CopyIf(int* pDest, const int* pSource)
{
    if (pSource)
        *pDest = *pSource;
}

// 0x00000001404082A0
void MISSILES_SyncToClient(Target_14035EB80* pClient, D2GameStrc* pGame, D2UnitStrc* pMissile, int bSendPath)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return;
    if (!(pMissile->dwFlagEx & 0x400))
        return;
    D2UnitStrc* pOwner = sub_00000001403772D0(pGame, pMissile->dwOwnerType, pMissile->dwOwnerGUID);
    if (!pOwner)
        return;
    D2MissilesTxt* pMissilesTxt = sub_00000001400DD730(pGame->nVersion, pMissile->dwClassId);
    if (!pMissilesTxt)
        return;
    if (!(pMissilesTxt->nMissileFlags & 0x20) && !pMissile->nField1B4)
        return;

    Packet_14035E560 tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    tPacket.nHeader = 0x73;
    tPacket.nField01 = 0;
    tPacket.nEntries = 1;
    tPacket.nLevel = MISSILE_GetLevel(pMissile);
    tPacket.nField09 = pMissile->nField12C;
    const int nOwnerType = pOwner ? pOwner->dwUnitType : 6;
    tPacket.nOwnerType = nOwnerType;
    tPacket.nOwnerGUID = pOwner->dwUnitId;
    Entry_14035E560& tEntry = tPacket.aEntries[0];
    tEntry.nMissileGUID = pMissile->dwUnitId;
    tEntry.nMissileId = (unsigned short)MISSILE_GetClassId(pMissile);
    tEntry.nX = CLIENTS_GetUnitX(pMissile);
    tEntry.nY = CLIENTS_GetUnitY(pMissile);
    if (bSendPath)
    {
        tEntry.nFirstX = (signed char)(sub_000000014027DA70(pMissile) - tEntry.nX);
        tEntry.nFirstY = (signed char)(sub_000000014027DAD0(pMissile) - tEntry.nY);
    }
    tEntry.nCurrentFrame = (short)MISSILE_GetCurrentFrame(pMissile);
    tEntry.nField1C = MISSILE_GetField0E(pMissile);
    tEntry.nPierce = (unsigned char)STATLIST_UnitGetStatValue(pMissile, 0x148, 0);
    CopyIf(&tEntry.nField1E, MISSILE_GetField30(pMissile));
    if (int* pField34 = MISSILE_GetField34(pMissile))
        tEntry.nField22 = *pField34;
    tEntry.tTarget.nUnitId = -1;
    tEntry.tTarget.nUnitType = 6;
    tEntry.tSource.nUnitId = -1;
    tEntry.tSource.nUnitType = 6;
    tEntry.nField26 = MISSILE_GetField3C(pMissile);
    tEntry.nField2A = MISSILE_GetField38(pMissile);
    tEntry.nSeedLow = pMissile->nSeedLow;
    tEntry.nSeedHigh = pMissile->nSeedHigh;
    if (OwnerId_1404082A0* pOwnerId = MISSILE_GetOwnerId(pMissile))
        tEntry.tOwnerId = *pOwnerId;
    sub_000000014035E560(pClient, &tPacket);
}
