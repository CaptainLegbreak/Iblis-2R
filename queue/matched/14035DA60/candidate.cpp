// Sends a client the unit-targeted update packet (0x4C, or 0x99 for the alternate form). When the client can't see
// the target unit, sends the plain position form (0x4D or 0x9A) with the unit's current coordinates instead.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
int sub_000000014027DAD0(D2UnitStrc* pUnit);   // 0x000000014027DAD0
int sub_000000014027DA70(D2UnitStrc* pUnit);   // 0x000000014027DA70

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
    int nId;                    // 0x000
    char pad004[0x2DC];
    D2GameStrc* pSession;       // 0x2E0  the game the client is in
};
bool sub_000000014035D8A0(Target_14035EB80* client, D2UnitStrc* unit);   // 0x000000014035D8A0
void sub_000000014035FA10(Target_14035EB80*);   // 0x000000014035FA10
void sub_000000014035D980(Target_14035EB80* target, unsigned char type, int id, unsigned short a, unsigned short b, int value, unsigned short c, unsigned short d, unsigned short e, unsigned char flags, int alternate);   // 0x000000014035D980

#pragma pack(push, 1)
struct UnitPacket_000000014035DA60
{
    unsigned char nCommand;     // 0x00
    unsigned char nType;        // 0x01
    int nId;                    // 0x02
    unsigned short nA;          // 0x06
    unsigned char nFlags;       // 0x08
    unsigned char nUnitType;    // 0x09
    int nUnitId;                // 0x0A
    unsigned short nB;          // 0x0E
    unsigned short nC;          // 0x10
    unsigned short nD;          // 0x12
};
#pragma pack(pop)

// 0x000000014035DA60
void sub_000000014035DA60(Target_14035EB80* pClient, unsigned char nType, int nId, unsigned char nUnitType, int nUnitId,
                          unsigned short nA, unsigned short nB, unsigned short nC, unsigned short nD,
                          unsigned char nFlags, int bAlternate)
{
    D2_ASSERT(pClient);
    D2UnitStrc* pUnit = sub_00000001403772D0(pClient->pSession, nUnitType, nUnitId);
    if (sub_000000014035D8A0(pClient, pUnit))
    {
        UnitPacket_000000014035DA60 tPacket;
        tPacket.nCommand = bAlternate ? 0x99 : 0x4C;
        tPacket.nType = nType;
        tPacket.nId = nId;
        tPacket.nA = nA;
        tPacket.nB = nB;
        tPacket.nC = nC;
        tPacket.nFlags = nFlags;
        tPacket.nD = nD;
        tPacket.nUnitType = nUnitType;
        tPacket.nUnitId = nUnitId;
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket),
                                         reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
    else
    {
        int nY = sub_000000014027DAD0(pUnit);
        int nX = sub_000000014027DA70(pUnit);
        sub_000000014035D980(pClient, nType, nId, nX, nY, nA, nB, nC, nD, nFlags, bAlternate);
    }
}
