#include "D2Assert.h"

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;                                // 0x00
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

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
struct D2GameStrc;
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
int sub_000000014023A4B0(Unit* unit);   // 0x000000014023A4B0

struct Row_1402F0880
{
    int nEvent;                             // 0x00
    int n04;
    void* p08;
};
extern Row_1402F0880 g_00000001419011A8[];   // 0x00000001419011A8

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
struct Packet_1402F0880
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

Unit* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
// iblis: differs the client's player is this file's Unit view of D2UnitStrc.

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x268];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    Unit* pPlayer;                          // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
};

__forceinline Unit* GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    Unit* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

// Tells a client that another player stopped: the event the row gives, the position and the life percentage.
// 0x00000001402F0BE0
void sub_00000001402F0BE0(void* pGame, Unit* pUnit, D2ClientStrc* pClient, int nRow)
{
    D2_ASSERT(pClient);
    if (pUnit == GetPlayer(pClient))
        return;
    int nLife = sub_000000014023A4B0(pUnit);
    int nEvent = g_00000001419011A8[nRow].nEvent;
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    Packet_1402F0880 tPacket;
    tPacket.nCommand = 0x0D;
    tPacket.nType = 0;
    tPacket.nId = pUnit->id;
    tPacket.nEvent = (unsigned char)nEvent;
    tPacket.nX = (unsigned short)nX;
    tPacket.nY = (unsigned short)nY;
    tPacket.nMode = 0;
    tPacket.nLife = (unsigned char)nLife;
    sub_00000001403147B0(reinterpret_cast<Target_140313930*>(pClient));
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}
