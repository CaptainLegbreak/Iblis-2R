#include "D2Assert.h"
// Sends packet 0x22 (12 bytes) about a unit to a client: unit type and id, a 16-bit value, a byte, and whether the
// unit is in state 7.
struct StatList_140310F30 {char padding[0x1C];int flags;char gap20[0xAF0-0x20];unsigned int StatFlags[2];};
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int); // 0x000000014032BC80
struct Unit_140310F30 {int type;char padding[0x84];StatList_140310F30* stats;char gap90[0x1BD-0x90];unsigned char tableIndex;};
struct D2DataTablesStrc {char padding[0x298];int nStatesTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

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

struct Target_140313930 {int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0

struct Client_140310F30
{
    Target_140313930 tTarget;       // 0x000
    char pad004[0x2B0 - 0x004];
    D2GameStrc* pGame;              // 0x2E0
};

#pragma pack(push, 1)
struct Packet_140310F30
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

inline bool HasState7_140310F30(Unit_140310F30* pUnit)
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

// 0x0000000140310F30
void sub_0000000140310F30(Client_140310F30* pClient, unsigned char nUnitType, int nUnitId, short n07, unsigned char n09)
{
    Packet_140310F30 tPacket;
    tPacket.n09 = n09;
    tPacket.nCommand = 0x22;
    tPacket.nUnitType = nUnitType;
    tPacket.n02 = 0;
    tPacket.nUnitId = nUnitId;
    tPacket.n07 = n07;
    tPacket.n0A = 0;
    D2_ASSERT(pClient);
    Unit_140310F30* pUnit = (Unit_140310F30*)sub_000000014032BC80(pClient->pGame, nUnitType, nUnitId);
    tPacket.bState7 = pUnit && HasState7_140310F30(pUnit);
    sub_00000001403147B0(&pClient->tTarget);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->tTarget.nId, &tRange);
}
