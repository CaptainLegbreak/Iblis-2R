#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x004[0x26C - 0x04];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char unk0x2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
};
struct D2FloatVectorStrc
{
    float fX;                               // 0x00
    float fY;                               // 0x04
};
struct MovePath_1402F03A0
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x8];
    unsigned short wDestX;                  // 0x10
    unsigned short wDestY;                  // 0x12
    char unk0x14[0x48 - 0x14];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x4];
    int nMoveKind;                          // 0x50
    char unk0x54[0x70 - 0x54];
    D2UnitStrc* pTargetUnit;                // 0x70
    char unk0x78[0x22C - 0x78];
    D2FloatVectorStrc tDirection;           // 0x22C
    float fSpeed;                           // 0x234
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
        MovePath_1402F03A0* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
};
struct Target_140313930;
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, StringRange_140313930* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Row_1402F03A0
{
    void* p00;                              // 0x00
    int nEvent;                             // 0x08
    int nTargetEvent;                       // 0x0C
};
extern Row_1402F03A0 g_00000001419011A0[];   // 0x00000001419011A0

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int sub_00000001402EA050(D2UnitStrc* pOwner, D2UnitStrc* pUnit);   // 0x00000001402EA050
unsigned short sub_000000014028B1A0(const D2FloatVectorStrc* pDirection, float fSpeed, bool bFlag);   // 0x000000014028B1A0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void sub_000000014030E450(Target_140313930* target, void*, void*, int value, unsigned char field6, unsigned short field7, unsigned short field9, unsigned char fieldB, unsigned short fieldC, unsigned short fieldE);   // 0x000000014030E450

inline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pUnit = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pUnit)
        pClient->pPlayer = nullptr;
    return pUnit;
}
inline MovePath_1402F03A0* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
inline D2UnitStrc* PATH_GetTargetUnit(const MovePath_1402F03A0* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}
inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2UnitStrc* pTarget = PATH_GetTargetUnit(UNITS_GetDynamicPath(pUnit));
    return pTarget != pUnit ? pTarget : nullptr;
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

template <class Packet>
__forceinline void CLIENTS_Send(D2ClientStrc* pClient, const Packet& tPacket)
{
    sub_00000001403147B0((Target_140313930*)pClient);
    StringRange_140313930 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}
#pragma pack(push, 1)
struct PacketMoveToUnit
{
    unsigned char nCommand;                 // 0x00
    unsigned char nType;                    // 0x01
    int nId;                                // 0x02
    unsigned char nEvent;                   // 0x06
    unsigned char nTargetType;              // 0x07
    int nTargetId;                          // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
};
struct PacketMoveDirection
{
    unsigned char nCommand;                 // 0x00
    unsigned char nType;                    // 0x01
    int nId;                                // 0x02
    unsigned short nDirection;              // 0x06
    unsigned char n08;                      // 0x08
    unsigned short nX;                      // 0x09
    unsigned short nY;                      // 0x0B
};
#pragma pack(pop)
inline void SendMoveToUnit(D2ClientStrc* pClient, unsigned char nType, int nId, unsigned char nEvent, unsigned char nTargetType, int nTargetId, unsigned short nX, unsigned short nY)
{
    PacketMoveToUnit tPacket;
    tPacket.nCommand = 0x10;
    tPacket.nType = nType;
    tPacket.nId = nId;
    tPacket.nEvent = nEvent;
    tPacket.nTargetType = nTargetType;
    tPacket.nTargetId = nTargetId;
    tPacket.nX = nX;
    tPacket.nY = nY;
    CLIENTS_Send(pClient, tPacket);
}
__forceinline void SendMoveToPlace(D2ClientStrc* pClient, int nId, unsigned char nEvent, unsigned short nTargetX, unsigned short nTargetY, unsigned char n0B, unsigned short nX, unsigned short nY)
{
    sub_000000014030E450((Target_140313930*)pClient, nullptr, nullptr, nId, nEvent, nTargetX, nTargetY, n0B, nX, nY);
}
inline int UNITS_GetType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline int UNITS_GetId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitId : -1; }
inline unsigned short PATH_GetTargetX(MovePath_1402F03A0* pPath) { return pPath ? pPath->wDestX : 0; }
inline unsigned short PATH_GetTargetY(MovePath_1402F03A0* pPath) { return pPath ? pPath->wDestY : 0; }
inline unsigned char GetEvent(int nRow) { return g_00000001419011A0[nRow].nEvent; }
inline unsigned char GetTargetEvent(int nRow) { return g_00000001419011A0[nRow].nTargetEvent; }
inline void SendMoveDirection(D2ClientStrc* pClient, unsigned char nType, int nId, unsigned short nDirection, unsigned char n08, unsigned short nX, unsigned short nY)
{
    PacketMoveDirection tPacket;
    tPacket.nCommand = 0x24;
    tPacket.nType = nType;
    tPacket.nId = nId;
    tPacket.nDirection = nDirection;
    tPacket.n08 = n08;
    tPacket.nX = nX;
    tPacket.nY = nY;
    CLIENTS_Send(pClient, tPacket);
}

// Tells a client that another player moves: towards a unit the client can see, in a direction, or to a place.
// 0x00000001402F03A0
void sub_00000001402F03A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient, int nRow)
{
    if (pUnit == CLIENTS_GetPlayerFromClient(pClient))
        return;
    MovePath_1402F03A0* pPath = UNITS_GetDynamicPath(pUnit);
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!(pPath->dwFlags & 0x20))
        return;
    if (pTarget && sub_00000001402EA050(pTarget, (D2UnitStrc*)pClient))
    {
        SendMoveToUnit(pClient, 0, UNITS_GetId(pUnit), GetTargetEvent(nRow), UNITS_GetType(pTarget), UNITS_GetId(pTarget), UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
    }
    else if (pPath->nMoveKind == 17)
    {
        const unsigned short nDirection = sub_000000014028B1A0(&pPath->tDirection, pPath->fSpeed, nRow == 3);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        SendMoveDirection(pClient, 0, pUnit->dwUnitId, nDirection, 0, nX, nY);
    }
    else
    {
        SendMoveToPlace(pClient, UNITS_GetId(pUnit), GetEvent(nRow), PATH_GetTargetX(pPath), PATH_GetTargetY(pPath), 0, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
    }
}
