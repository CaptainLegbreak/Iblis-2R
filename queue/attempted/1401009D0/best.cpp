#include "D2Assert.h"
struct Unit {char padding[0x1BD];unsigned char tableIndex;};
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
struct D2DataTablesStrc {char padding[0x11F0];int nSkillDescRecords;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270
    char aData[0x1C];
};
extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330

// One slot of the skill table, as this function fills it.
#pragma pack(push, 4)
struct Slot_1401009D0
{
    int nSkillId;                           // 0x00
    int nOwnerGUID;                         // 0x04
    bool bLeft;                             // 0x08
    int nC;                                 // 0x0C
    long long n10;                          // 0x10
    int n18;                                // 0x18

    Slot_1401009D0(int nId, int nGUID, bool b) : nSkillId(nId), nOwnerGUID(nGUID), bLeft(b), nC(4), n10(0xFF), n18(0) {}
};
#pragma pack(pop)

struct Packet_1401009D0
{
    unsigned char nCmd;                     // 0x00
    unsigned char nSlot;                    // 0x01
    unsigned short wSkill;                  // 0x02
    int nOwnerGUID;                         // 0x04
};

// The data table version of the local player, or the default one when there is no player.
inline unsigned char GetPlayerVersion_1401009D0()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        return pUnit ? pUnit->tableIndex : 0;
    }
    return g_0000000141D67CD0;
}

// Stores the skill a packet binds to a slot of the skill table (-1 when the id is past the skill table).
// 0x00000001401009D0
void sub_00000001401009D0(Packet_1401009D0* pPacket)
{
    int bLeft = pPacket->wSkill & 0x8000;
    int nSkillId = pPacket->wSkill & 0xFFF;
    unsigned char nVersion = GetPlayerVersion_1401009D0();
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nSkillId > g_aDataTables[nVersion].pDataTables->nSkillDescRecords)
        nSkillId = -1;
    *(Slot_1401009D0*)g_0000000141E12330[pPacket->nSlot].aData = Slot_1401009D0(nSkillId, pPacket->nOwnerGUID, bLeft != 0);
}
