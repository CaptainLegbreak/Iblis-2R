#include "D2Assert.h"
struct Unit {char padding[0x1BD];unsigned char tableIndex;};
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
struct D2DataTablesStrc {char padding[0xF98];int nSkillsTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

// One known skill entry (0x20 bytes).
struct KnownSkill_1400FF6A0
{
    short wSkillId;                         // 0x00
    char pad0x02[0x17];
    bool bSeen;                             // 0x19
    char pad0x1A[0x06];
};
extern void* g_0000000141E148C8;   // 0x0000000141E148C8
extern unsigned long long g_0000000141E148D0;   // 0x0000000141E148D0

#pragma pack(push, 2)
struct Packet_1400FF6A0
{
    unsigned char nCmd;                     // 0x00
    unsigned char nUnk01;                   // 0x01
    short aSkills[12];                      // 0x02
};
#pragma pack(pop)

inline unsigned char GetPlayerVersion_1400FF6A0()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        if (!pUnit)
            return 0;
        return pUnit->tableIndex;
    }
    return g_0000000141D67CD0;
}

inline D2DataTablesStrc* GetDataTables_1400FF6A0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Marks every known skill that the packet lists (ids past the skill table are skipped).
// 0x00000001400FF6A0
void sub_00000001400FF6A0(const Packet_1400FF6A0* pPacket)
{
    Packet_1400FF6A0 tPacket = *pPacket;
    unsigned char nVersion = GetPlayerVersion_1400FF6A0();
    for (long long i = 0; i < 12; ++i)
    {
        D2DataTablesStrc* pTables = GetDataTables_1400FF6A0(nVersion);
        short nSkillId = tPacket.aSkills[i];
        if (nSkillId < pTables->nSkillsTxtRecordCount)
        {
            for (unsigned long long j = 0; j < g_0000000141E148D0; ++j)
            {
                KnownSkill_1400FF6A0* pSkills = (KnownSkill_1400FF6A0*)g_0000000141E148C8;
                if (pSkills[j].wSkillId == nSkillId)
                    pSkills[j].bSeen = true;
            }
        }
    }
}
