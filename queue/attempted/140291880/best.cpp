#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_1400F94C0
{
    char aData[0x144];
};

struct Record_1401B7560
{
    char unk0x00[0x74];
    short nStat;                            // 0x74
    char unk0x76[0x2EC - 0x76];
};

struct D2DataTablesStrc
{
    char unk0x000[0x458];
    short* pSkillIds;                       // 0x458
    unsigned long long nSkillIds;           // 0x460
    char unk0x468[0x1290 - 0x468];
    Record_1400F94C0* pRecords_1368;        // 0x1290
    unsigned long long nRecords_1368;       // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct D2UnitStrc
{
    char unk0x000[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_140254A60;
struct Unit_140254A60;
struct Owner_140250EA0;
struct Info_140250EA0;

uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nId);   // 0x0000000140254A60
Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(Owner_140250EA0* pOwner, int nKey, Info_140250EA0* pInfo);   // 0x0000000140250EA0
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

__forceinline int GetStat(Entry_140254A60* pEntry, uint8_t nVersion, int nStat, int nLayer)
{
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0((Owner_140250EA0*)pEntry, (nStat << 16) | nLayer, (Info_140250EA0*)pRecord);
}

// Sums, over the version's list of skills the unit has, the stat that each skill's record names (stat 350 of the
// skill picks the record).
// 0x0000000140291880
int sub_0000000140291880(D2UnitStrc* pUnit)
{
    int nTotal = 0;
    D2_ASSERT(pUnit);
    const uint8_t nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesSlotStrc* pSlot = &g_0000000141E14C40[nVersion];
    short* pId = pSlot->pDataTables->pSkillIds;
    short* pEnd = pId + pSlot->pDataTables->nSkillIds;
    for (; pId != pEnd; ++pId)
    {
        const int nId = *pId;
        if (!sub_000000014029D380(pUnit, nId))
            continue;
        Entry_140254A60* pEntry = sub_0000000140254A60((Unit_140254A60*)pUnit, nId);
        if (!pEntry)
            continue;
        Record_1401B7560* pSkill = sub_000000014006CD90(nVersion, GetStat(pEntry, nVersion, 0x15E, 0));
        if (!pSkill)
            continue;
        const int nStat = pSkill->nStat;
        if (nStat < 0 || nStat >= (int)pSlot->pDataTables->nRecords_1368)
            continue;
        nTotal += GetStat(pEntry, nVersion, nStat, 0);
    }
    return nTotal;
}
