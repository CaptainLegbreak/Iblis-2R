#include "D2Assert.h"
#include <string.h>

struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];
    D2UnitStrc* pMonsterList[128];
    D2UnitStrc* pObjectList[128];
    D2UnitStrc* pItemList[128];
    D2UnitStrc* pMissileList[128];
};
struct Target_140313930
{
    int nId;                                // 0x000
    char unk0x004[0x2B0 - 4];
    D2GameStrc* pSession;                   // 0x2B0: the client's game
};
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void Send(int nId, StringRange_140313930* pRange);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct D2PathPoint_14030E810
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct DynamicPath_14030E810
{
    unsigned short nXOffset;                // 0x000
    unsigned short nXPos;                   // 0x002
    unsigned short nYOffset;                // 0x004
    unsigned short nYPos;                   // 0x006
    char unk0x008[0x34 - 0x08];
    int nUnk34;                             // 0x034: the number of points
    char unk0x038[0x50 - 0x38];
    int nUnk50;                             // 0x050: the path's type
    char unk0x054[0xB8 - 0x54];
    int nUnkB8;                             // 0x0B8: the group of 15 points to send next
    char unk0x0BC;
    unsigned char nUnkBD;                   // 0x0BD
    char unk0x0BE[0xC8 - 0xBE];
    union
    {
        D2PathPoint_14030E810 aPoints[75];          // 0x0C8
        D2PathPoint_14030E810 aGroups[5][15];       // 0x0C8: the same points in groups of 15
    };
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x38 - 0x0C];
    union
    {
        DynamicPath_14030E810* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x88 - 0x40];
    StatList* stats;                        // 0x088
    char unk0x090[0x158 - 0x90];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
#pragma pack(push, 1)
struct D2GSPacketSrvMove_14030E810
{
    unsigned char nHeader;                  // 0x00
    int nUnitGUID;                          // 0x01
    unsigned char n05;                      // 0x05
    unsigned short nTargetX;                // 0x06
    unsigned short nTargetY;                // 0x08
    unsigned short nX;                      // 0x0A
    unsigned short nY;                      // 0x0C
    unsigned char n0E;                      // 0x0E
    unsigned char n0F;                      // 0x0F
    unsigned char nPathType;                // 0x10
    short nVelocity;                        // 0x11
    unsigned char n13;                      // 0x13
    unsigned char nPoints;                  // 0x14
    unsigned char nPointGroup;              // 0x15
    D2PathPoint_14030E810 aPoints[15];      // 0x16
};
#pragma pack(pop)

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
__forceinline D2GameStrc* CLIENTS_GetGame(Target_140313930* pClient)
{
    D2_ASSERT(pClient);
    return pClient->pSession;
}
__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    }
    return nullptr;
}
__forceinline DynamicPath_14030E810* UNITS_GetDynamicPath(D2UnitStrc* ptUnit)
{
    D2_ASSERT(ptUnit->dwUnitType != 5);
    return ptUnit->pPath;
}
__forceinline int PATH_GetTargetX(DynamicPath_14030E810* pPath)
{
    if (pPath->nUnk34 != 0)
        return pPath->aPoints[pPath->nUnk34 - 1].nX;
    return 0;
}
__forceinline int PATH_GetTargetY(DynamicPath_14030E810* pPath)
{
    if (pPath->nUnk34 != 0)
        return pPath->aPoints[pPath->nUnk34 - 1].nY;
    return 0;
}
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
__forceinline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
__forceinline int ClampToShort_14030E810(int nValue)
{
    int nLow = nValue > -0x8000 ? nValue : -0x8000;
    if (nLow < 0x7FFF)
        return nLow;
    return 0x7FFF;
}
// Copies the next group of up to 15 points and gives their number and the packet's size.
__forceinline unsigned char CopyPoints_14030E810(DynamicPath_14030E810* pPath, D2PathPoint_14030E810* pPoints, unsigned char* pSize)
{
    int nTake = 0;
    *pSize = 0x16;
    const unsigned char nTotal = (unsigned char)pPath->nUnk34;
    if (nTotal != 0)
    {
        const int nLeft = nTotal - pPath->nUnkB8 * 15;
        nTake = nLeft < 0 ? 0 : nLeft > 15 ? 15 : nLeft;
        const int nBytes = nTake * (int)sizeof(D2PathPoint_14030E810);
        if (nTake > 0)
            memcpy(pPoints, pPath->aGroups[pPath->nUnkB8], nBytes);
        const int nPacket = nBytes + 0x16;
        if (nPacket > 0xFF)
        {
            *pSize = 0;
            return 0;
        }
        *pSize = (unsigned char)nPacket;
    }
    return (unsigned char)nTake;
}
__forceinline void D2GAME_PACKETS_Send(Target_140313930* pTarget, const void* pPacket, int nSize)
{
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

// Tells a client that a monster walks to a unit or place, with the points of its path.
// 0x000000014030E810
void sub_000000014030E810(Target_140313930* pClient, unsigned char nHeader, int nUnitGUID, unsigned char n05, unsigned short nTargetX, unsigned short nTargetY, unsigned char n0E, unsigned char n0F)
{
    D2GSPacketSrvMove_14030E810 tPacket = {};
    tPacket.nHeader = nHeader;
    tPacket.nUnitGUID = nUnitGUID;
    tPacket.n05 = n05;
    tPacket.nTargetX = nTargetX;
    tPacket.nTargetY = nTargetY;
    D2UnitStrc* pUnit = SUNIT_GetServerUnit(CLIENTS_GetGame(pClient), 1, nUnitGUID);
    if (!pUnit)
        return;
    DynamicPath_14030E810* pPath = UNITS_GetDynamicPath(pUnit);
    tPacket.n0E = n0E;
    tPacket.n0F = n0F;
    tPacket.nPathType = (unsigned char)pPath->nUnk50;
    switch (tPacket.nPathType)
    {
    case 5:
    case 6:
        tPacket.nPathType = 1;
        tPacket.nTargetX = (unsigned short)PATH_GetTargetX(pPath);
        tPacket.nTargetY = (unsigned short)PATH_GetTargetY(pPath);
        break;
    case 8:
        tPacket.nPathType = 11;
        break;
    }
    tPacket.nX = (unsigned short)UNITS_GetXPosition(pUnit);
    tPacket.nY = (unsigned short)UNITS_GetYPosition(pUnit);
    tPacket.nVelocity = (short)ClampToShort_14030E810(STATLIST_GetUnitStat(pUnit, 67, 0));
    tPacket.n13 = pPath->nUnkBD;
    unsigned char nSize;
    tPacket.nPoints = CopyPoints_14030E810(pPath, tPacket.aPoints, &nSize);
    tPacket.nPointGroup = (unsigned char)pPath->nUnkB8;
    D2GAME_PACKETS_Send(pClient, &tPacket, nSize);
}
