#include "D2Assert.h"
// Sends packet 0x22 (12 bytes) about a unit to a client: unit type and id, a 16-bit value, a byte, and whether the
// unit is in state 7.
struct StatList_14035C180 {char padding[0x1C];int flags;char gap20[0xB30-0x20];unsigned int StatFlags[2];};
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, int); // 0x00000001403772D0
struct Unit_14035C180 {int type;char padding[0x84];StatList_14035C180* stats;char gap90[0x1BD-0x90];unsigned char tableIndex;};
struct D2DataTablesStrc {char padding[0x2D0];int nStatesTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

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

struct Target_14035EB80 {int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10

struct Client_14035C180
{
    Target_14035EB80 tTarget;       // 0x000
    char pad004[0x2E0 - 0x004];
    D2GameStrc* pGame;              // 0x2E0
};

#pragma pack(push, 1)
struct Packet_14035C180
{
    unsigned char nCommand;         // 0x00
    unsigned char nUnitType;        // 0x01
    unsigned char n02;              // 0x02
    int nUnitId;                    // 0x03
    short n07;                      // 0x07
    unsigned char n09;              // 0x09
    unsigned char n0A;              // 0x0A
    unsigned char bState7;          // 0x0B
};
#pragma pack(pop)

inline bool HasState7_14035C180(Unit_14035C180* pUnit)
{
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    unsigned char version = pUnit->tableIndex;
    D2_ASSERT(version >= 1 && version <= 3);
    return g_aDataTables[version].pDataTables->nStatesTxtRecordCount > 7 && pUnit->stats && pUnit->stats->flags < 0 && (pUnit->stats->StatFlags[0] & 0x80);
}

// 0x000000014035C180
void sub_000000014035C180(Client_14035C180* pClient, unsigned char nUnitType, int nUnitId, short n07, unsigned char n09)
{
    Packet_14035C180 tPacket;
    tPacket.n09 = n09;
    tPacket.nCommand = 0x22;
    tPacket.nUnitType = nUnitType;
    tPacket.n02 = 0;
    tPacket.nUnitId = nUnitId;
    tPacket.n07 = n07;
    tPacket.n0A = 0;
    D2_ASSERT(pClient);
    Unit_14035C180* pUnit = (Unit_14035C180*)sub_00000001403772D0(pClient->pGame, nUnitType, nUnitId);
    tPacket.bState7 = pUnit && HasState7_14035C180(pUnit);
    sub_000000014035FA10(&pClient->tTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->tTarget.nId, &tRange);
}
