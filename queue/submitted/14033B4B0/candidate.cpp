#include "D2Assert.h"

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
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

struct Target_14035EB80
{
    int nId;                                // 0x00
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct D2DynamicPathStrc
{
    unsigned short n00;
    unsigned short nX;                      // 0x02
    unsigned short n04;
    unsigned short nY;                      // 0x06
    int n08;
    int n0C;
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct Unit
{
    int type;                               // 0x00
    int n04;
    int id;                                 // 0x08
    char pad0C[0x38 - 0x0C];
    D2DynamicPathStrc* pDynamicPath;                // 0x38
    char pad40[0x110 - 0x40];
    unsigned char nMode110;                 // 0x110
};
int sub_0000000140281450(Unit* unit);   // 0x0000000140281450

struct Row_14033B4B0
{
    int nEvent;                             // 0x00
    int n04;
    void* p08;
};
extern Row_14033B4B0 g_00000001419F0218[];   // 0x00000001419F0218

inline int UNITS_GetY(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
inline int UNITS_GetX(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

#pragma pack(push, 1)
struct Packet_14033B4B0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nType;                    // 0x01
    int nId;                                // 0x02
    unsigned char nEvent;                   // 0x06
    unsigned short nX;                      // 0x07
    unsigned short nY;                      // 0x09
    unsigned char nMode;                    // 0x0B
    unsigned char nLife;                    // 0x0C
};
#pragma pack(pop)

static __forceinline void SendUnitStop(Target_14035EB80* pTarget, unsigned char nType, int nId, unsigned char nEvent, unsigned short nX,
    unsigned short nY, unsigned char nMode, unsigned char nLife)
{
    Packet_14033B4B0 tPacket;
    tPacket.nCommand = 0x0D;
    tPacket.nType = nType;
    tPacket.nId = nId;
    tPacket.nEvent = nEvent;
    tPacket.nX = nX;
    tPacket.nY = nY;
    tPacket.nMode = nMode;
    tPacket.nLife = nLife;
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}

// Tells a client that a player stopped: the event the row gives, the position, the mode and the life percentage.
// 0x000000014033B4B0
void sub_000000014033B4B0(void* pGame, Unit* pUnit, Target_14035EB80* pTarget, int nRow)
{
    int nEvent = g_00000001419F0218[nRow].nEvent;
    D2_ASSERT(pUnit);
    int nMode = pUnit->nMode110;
    int nLife = sub_0000000140281450(pUnit);
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    SendUnitStop(pTarget, 0, pUnit->id, nEvent, nX, nY, nMode, nLife);
}
