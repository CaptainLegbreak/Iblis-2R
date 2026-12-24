#include "D2Assert.h"
struct Unit {char padding[0x1BD];unsigned char tableIndex;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
extern int g_PlayerIndex; // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct D2DataTablesStrc {char padding[0xF60];int nSkillsTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

// One known skill entry (0x20 bytes).
struct KnownSkill_1400E3490
{
    short wSkillId;                         // 0x00
    char pad0x02[0x17];
    bool bSeen;                             // 0x19
    char pad0x1A[0x06];
};
extern void* g_0000000141D25648;   // 0x0000000141D25648
extern unsigned long long g_0000000141D25650;   // 0x0000000141D25650

#pragma pack(push, 2)
struct Packet_1400E3490
{
    unsigned char nCmd;                     // 0x00
    unsigned char nUnk01;                   // 0x01
    short aSkills[12];                      // 0x02
};
#pragma pack(pop)

inline unsigned char GetPlayerVersion_1400E3490()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (!pUnit)
            return 0;
        return pUnit->tableIndex;
    }
    return g_0000000141C78ABF;
}

inline D2DataTablesStrc* GetDataTables_1400E3490(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Marks every known skill that the packet lists (ids past the skill table are skipped).
// 0x00000001400E3490
void sub_00000001400E3490(const Packet_1400E3490* pPacket)
{
    Packet_1400E3490 tPacket = *pPacket;
    unsigned char nVersion = GetPlayerVersion_1400E3490();
    for (long long i = 0; i < 12; ++i)
    {
        D2DataTablesStrc* pTables = GetDataTables_1400E3490(nVersion);
        short nSkillId = tPacket.aSkills[i];
        if (nSkillId < pTables->nSkillsTxtRecordCount)
        {
            for (unsigned long long j = 0; j < g_0000000141D25650; ++j)
            {
                KnownSkill_1400E3490* pSkills = (KnownSkill_1400E3490*)g_0000000141D25648;
                if (pSkills[j].wSkillId == nSkillId)
                    pSkills[j].bSeen = true;
            }
        }
    }
}
