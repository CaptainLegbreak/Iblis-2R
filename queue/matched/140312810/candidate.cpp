// Sends a client the unit-targeted update packet (0x4C, or 0x99 for the alternate form). When the client can't see
// the target unit, sends the plain position form (0x4D or 0x9A) with the unit's current coordinates instead.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0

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
    int nId;                    // 0x000
    char pad004[0x2AC];
    D2GameStrc* pSession;       // 0x2E0  the game the client is in
};
bool sub_0000000140312650(Target_140313930* client, D2UnitStrc* unit);   // 0x0000000140312650
void sub_00000001403147B0(Target_140313930*);   // 0x00000001403147B0
void sub_0000000140312730(Target_140313930* target, unsigned char type, int id, unsigned short a, unsigned short b, int value, unsigned short c, unsigned short d, unsigned short e, unsigned char flags, int alternate);   // 0x0000000140312730

#pragma pack(push, 1)
struct UnitPacket_0000000140312810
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

// 0x0000000140312810
void sub_0000000140312810(Target_140313930* pClient, unsigned char nType, int nId, unsigned char nUnitType, int nUnitId,
                          unsigned short nA, unsigned short nB, unsigned short nC, unsigned short nD,
                          unsigned char nFlags, int bAlternate)
{
    D2_ASSERT(pClient);
    D2UnitStrc* pUnit = sub_000000014032BC80(pClient->pSession, nUnitType, nUnitId);
    if (sub_0000000140312650(pClient, pUnit))
    {
        UnitPacket_0000000140312810 tPacket;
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
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket),
                                         reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
    }
    else
    {
        int nY = sub_0000000140236C40(pUnit);
        int nX = sub_0000000140236BE0(pUnit);
        sub_0000000140312730(pClient, nType, nId, nX, nY, nA, nB, nC, nD, nFlags, bAlternate);
    }
}
