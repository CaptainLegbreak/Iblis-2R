#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct StatList;
struct StatRecord;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PathPointStrc
{
    uint16_t X;                             // 0x00
    uint16_t Y;                             // 0x02
};

struct D2PathStrc
{
    uint16_t wOffsetX;                      // 0x00
    uint16_t wPosX;                         // 0x02
    uint16_t wOffsetY;                      // 0x04
    uint16_t wPosY;                         // 0x06
    char unk0x08[8];
    int nPosX;                              // 0x10
    int nPosY;                              // 0x14
    char unk0x18[0x34 - 0x18];
    int nPathPoints;                        // 0x34
    char unk0x38[0x50 - 0x38];
    int nPathType;                          // 0x50
    char unk0x54[0xB8 - 0x54];
    int nPage;                              // 0xB8
    char unk0xBC[0xC8 - 0xBC];
    D2PathPointStrc aPoints[78];            // 0xC8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char unk0x00C[0x38 - 0x00C];
    D2PathStrc* pPath;                      // 0x038
    char unk0x040[0x88 - 0x040];
    StatList* stats;                        // 0x088
    char unk0x090[0x158 - 0x090];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    uint8_t nVersion;                       // 0x1BD
};

struct Target_14035EB80
{
    int nId;                                // 0x000
    char unk0x004[0x2E0 - 0x004];
    D2GameStrc* pSession;                   // 0x2E0
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
StatRecord* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

#pragma pack(push, 1)
struct Packet_140359E10
{
    uint8_t nHeader;                        // 0x00
    unsigned int nUnitId;                   // 0x01
    uint8_t n05;                            // 0x05
    uint16_t nX;                            // 0x06
    uint16_t nY;                            // 0x08
    uint8_t n0A;                            // 0x0A
    int n0B;                                // 0x0B
    uint8_t n0F;                            // 0x0F
    uint8_t n10;                            // 0x10
    uint8_t nPathType;                      // 0x11
    short nVelocityPercent;                 // 0x12
    uint8_t n14;                            // 0x14
    uint8_t nPoints;                        // 0x15
    uint8_t nPage;                          // 0x16
    D2PathPointStrc aPoints[15];            // 0x17
};
#pragma pack(pop)

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline D2PathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nPosX;
    default:
        return pUnit->pPath ? pUnit->pPath->wPosX : 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nPosY;
    default:
        return pUnit->pPath ? pUnit->pPath->wPosY : 0;
    }
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline short ClampToShort(int n)
{
    if (n < -32768)
        n = -32768;
    if (n > 32767)
        n = 32767;
    return n;
}

inline uint8_t FillPoints(D2PathStrc* pPath, D2PathPointStrc* pPoints, uint8_t& nPoints)
{
    nPoints = 0;
    int nSize = 0x17;
    uint8_t nPathPoints = pPath->nPathPoints;
    if (nPathPoints)
    {
        int n = nPathPoints - 15 * pPath->nPage;
        if (n >= 0)
        {
            if (n > 15)
                n = 15;
            if (n > 0)
                memcpy(pPoints, &pPath->aPoints[15 * pPath->nPage], n * 4);
            nSize = n * 4 + 0x17;
            nPoints = n;
            if (nSize > 255)
            {
                nSize = 0;
                nPoints = 0;
            }
        }
    }
    return nSize;
}

// Tells a client where a monster is and which way it goes: the next 15 points of its path at most.
// 0x0000000140359E10
void sub_0000000140359E10(Target_14035EB80* pTarget, uint8_t nHeader, unsigned int nUnitId, uint8_t n05, uint8_t n0A, int n0B, uint8_t n0F, uint8_t n14, uint8_t n10)
{
    Packet_140359E10 tPacket = {};
    tPacket.nHeader = nHeader;
    tPacket.nUnitId = nUnitId;
    tPacket.n05 = n05;
    tPacket.n0A = n0A;
    tPacket.n0B = n0B;
    D2_ASSERT(pTarget);
    D2UnitStrc* pUnit = FindUnit(pTarget->pSession, 1, nUnitId);
    if (!pUnit)
        return;
    D2PathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    tPacket.nX = UNITS_GetXPosition(pUnit);
    tPacket.nY = UNITS_GetYPosition(pUnit);
    tPacket.n0F = n0F;
    tPacket.n10 = n10;
    tPacket.nPathType = (uint8_t)pPath->nPathType == 8 ? 11 : (uint8_t)pPath->nPathType;
    tPacket.nVelocityPercent = ClampToShort(STATLIST_UnitGetStatValue(pUnit, 67, 0));
    tPacket.n14 = n14;
    uint8_t nPoints;
    uint8_t nSize = FillPoints(pPath, tPacket.aPoints, nPoints);
    tPacket.nPoints = nPoints;
    tPacket.nPage = pPath->nPage;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = {reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + nSize};
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}
