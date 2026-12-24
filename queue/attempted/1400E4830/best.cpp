#include "D2Assert.h"
struct Unit {char padding[0x1BD];unsigned char tableIndex;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
extern int g_PlayerIndex; // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct D2DataTablesStrc {char padding[0x11F0];int nSkillDescRecords;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0

// One slot of the skill table, as this function fills it.
#pragma pack(push, 4)
struct Slot_1400E4830
{
    int nSkillId;                           // 0x00
    int nOwnerGUID;                         // 0x04
    bool bLeft;                             // 0x08
    int nC;                                 // 0x0C
    long long n10;                          // 0x10
    int n18;                                // 0x18

    Slot_1400E4830(int nId, int nGUID, bool b) : nSkillId(nId), nOwnerGUID(nGUID), bLeft(b), nC(4), n10(0xFF), n18(0) {}
};
#pragma pack(pop)

struct Packet_1400E4830
{
    unsigned char nCmd;                     // 0x00
    unsigned char nSlot;                    // 0x01
    unsigned short wSkill;                  // 0x02
    int nOwnerGUID;                         // 0x04
};

// The data table version of the local player, or the default one when there is no player.
inline unsigned char GetPlayerVersion_1400E4830()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
        return pUnit ? pUnit->tableIndex : 0;
    }
    return g_0000000141C78ABF;
}

// Stores the skill a packet binds to a slot of the skill table (-1 when the id is past the skill table).
// 0x00000001400E4830
void sub_00000001400E4830(Packet_1400E4830* pPacket)
{
    int bLeft = pPacket->wSkill & 0x8000;
    int nSkillId = pPacket->wSkill & 0xFFF;
    unsigned char nVersion = GetPlayerVersion_1400E4830();
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nSkillId > g_aDataTables[nVersion].pDataTables->nSkillDescRecords)
        nSkillId = -1;
    *(Slot_1400E4830*)g_0000000141D230B0[pPacket->nSlot].aData = Slot_1400E4830(nSkillId, pPacket->nOwnerGUID, bLeft != 0);
}
