#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2UnitStrc_14027D9A0;

struct D2GameStrc
{
    char unk0x0000[0x106];
    uint8_t nItemsTxtVersion;               // 0x0106
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};

struct D2ActiveRoomStrc
{
    char unk0x000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2DynamicPathStrc
{
    uint16_t wOffsetX;                      // 0x00
    uint16_t wPosX;                         // 0x02
    uint16_t wOffsetY;                      // 0x04
    uint16_t wPosY;                         // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};

struct D2ObjectDataStrc
{
    char unk0x00[0x18];
    int n18;                                // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2ObjectDataStrc* pObjectData;          // 0x010
    char unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
};

struct D2TxtRecord_000000014029C050
{
    char unk0x000[0x127];
    uint8_t nFlags;                         // 0x127
};

struct Target_14035EB80
{
    int nId;                                // 0x000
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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void* sub_0000000140280E20(D2UnitStrc* pUnit);   // 0x0000000140280E20
D2TxtRecord_000000014029C050* sub_000000014029C050(uint8_t nVersion, unsigned int nIndex);   // 0x000000014029C050
void sub_000000014035E450(Target_14035EB80* target, D2UnitStrc_14027D9A0* unit, unsigned char flags, unsigned short first, unsigned short second);   // 0x000000014035E450
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc* SUNIT_GetPortalOwner(D2GameStrc* g, D2UnitStrc* u);   // 0x0000000140378B50

#pragma pack(push, 1)
struct Packet0E_1403E6080
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
    uint8_t n6;                             // 0x06
    uint8_t bFlag;                          // 0x07
    int nMode;                              // 0x08
};

struct Packet4D_1403E6080
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
    int nValue;                             // 0x06
    uint8_t nByte;                          // 0x0A
    int nRest1;
    int nRest2;
    uint16_t nRest;
};
#pragma pack(pop)

template <class T>
inline void SendPacket(Target_14035EB80* pTarget, T& tPacket)
{
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->wPosX;
            pCoord->nY = pUnit->pDynamicPath->wPosY;
        }
        break;
    }
}

// Inferred: what the packet says travels as a small block and is narrowed with a check; that leaves the registers and the full
// width mask the image has.
struct ModeInfo_1403E6080
{
    uint8_t n6;
    int nMode;
    int nUnitId;
    int bFlag;
};

inline void Fill(Packet0E_1403E6080& t, const ModeInfo_1403E6080& tInfo)
{
    t.nHeader = 0x0E;
    t.nUnitType = 2;
    t.nUnitId = tInfo.nUnitId;
    t.n6 = tInfo.n6;
    const int bFlag = tInfo.bFlag;
    D2_ASSERT(bFlag == static_cast<uint8_t>(bFlag));
    t.bFlag = bFlag;
    t.nMode = tInfo.nMode;
}

inline void SendMode(Target_14035EB80* pTarget, D2UnitStrc* pObject)
{
    const ModeInfo_1403E6080 tInfo = { 3, static_cast<uint16_t>(pObject->mode), pObject->dwUnitId, static_cast<int>((pObject->dwFlags >> 1) & 1) };
    Packet0E_1403E6080 tPacket;
    Fill(tPacket, tInfo);
    SendPacket(pTarget, tPacket);
}

// Tells a client about an object's mode, then what else its record asks for: where a portal leads, or what an open object says.
// 0x00000001403E6080
void sub_00000001403E6080(D2GameStrc* pGame, D2UnitStrc* pObject, Target_14035EB80* pTarget)
{
    SendMode(pTarget, pObject);

    D2TxtRecord_000000014029C050* pRecord = sub_000000014029C050(pGame->nItemsTxtVersion, pObject->dwClassId);
    const uint8_t nFlags = pRecord->nFlags;
    if (!nFlags)
        return;
    if (nFlags & 4)
    {
        uint8_t nLevelId = 0xFF;
        D2CoordStrc tCoord = { 0, 0 };
        D2CoordStrc* pC = &tCoord;
        if (pObject->dwClassId == 0x3B)
        {
            D2UnitStrc* pOwner = SUNIT_GetPortalOwner(pGame, pObject);
            if (pOwner)
            {
                nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOwner));
                UNITS_GetCoords(pOwner, pC);
            }
        }
        sub_000000014035E450(pTarget, reinterpret_cast<D2UnitStrc_14027D9A0*>(pObject), nLevelId, tCoord.nX, tCoord.nY);
    }
    else if (pObject->mode == 1 && nFlags & 1)
    {
        const uint8_t* pByte = static_cast<const uint8_t*>(sub_0000000140280E20(pObject));
        uint8_t nByte = 0;
        if (pByte)
            nByte = *pByte;
        D2_ASSERT(pObject->dwUnitType == 2);
        const int nValue = pObject->pObjectData->n18;
        if (nValue != -1)
        {
            Packet4D_1403E6080 tPacket2;
            tPacket2.nHeader = 0x4D;
            tPacket2.nUnitType = 2;
            tPacket2.nUnitId = pObject->dwUnitId;
            tPacket2.nRest1 = 0;
            tPacket2.nRest2 = 0;
            tPacket2.nValue = nValue;
            tPacket2.nByte = nByte;
            tPacket2.nRest = 0;
            SendPacket(pTarget, tPacket2);
        }
    }
}
