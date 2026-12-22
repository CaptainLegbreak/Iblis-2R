#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_1400F94C0
{
    char aData[0x144];
};

struct Record_1401B7560
{
    char unk0x00[0x64];
    char nKind;                             // 0x64
    char unk0x65[0x74 - 0x65];
    short nStat;                            // 0x74
    char unk0x76[0x1B8 - 0x76];
    int nBase;                              // 0x1B8
    int nPerLevel;                          // 0x1BC
    char unk0x1C0[0x2EC - 0x1C0];
};

struct D2DataTablesStrc
{
    char unk0x000[0x458];
    short* pSkillIds;                       // 0x458
    unsigned long long nSkillIds;           // 0x460
    char unk0x468[0x11E8 - 0x468];
    Record_1401B7560* pRecords_11E8;        // 0x11E8
    unsigned long long nRecords_11F0;       // 0x11F0
    char unk0x11F8[0x1290 - 0x11F8];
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
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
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

// The player's total of a stat that its skills grant: for each skill the player has with a level, the skill's
// stat value times its base plus per-level amount.
// 0x0000000140203060
int sub_0000000140203060()
{
    D2UnitStrc* pUnit = (D2UnitStrc*)sub_0000000140073B10(g_0000000141EBE5EC);
    if (!pUnit)
        return 0;
    const uint8_t nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int nTotal = 0;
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
        Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, 0x15E);
        if (!pRecord)
            continue;
        const int nSkill = sub_0000000140250EA0((Owner_140250EA0*)pEntry, 0x15E0000, (Info_140250EA0*)pRecord);
        if (nSkill <= 0 || nSkill >= (int)pSlot->pDataTables->nRecords_11F0)
            continue;
        Record_1401B7560* pSkill = sub_000000014006CD90(nVersion, nSkill);
        if (!pSkill)
            continue;
        pRecord = sub_00000001400F94C0(nVersion, 0x15F);
        if (!pRecord)
            continue;
        const int nLevel = sub_0000000140250EA0((Owner_140250EA0*)pEntry, 0x15F0000, (Info_140250EA0*)pRecord);
        if (nLevel <= 0 || pSkill->nKind != 1)
            continue;
        const short sStat = pSkill->nStat;
        if (sStat < 0)
            continue;
        const int nStat = sStat;
        if (nStat >= (int)pSlot->pDataTables->nRecords_1368)
            continue;
        pRecord = sub_00000001400F94C0(nVersion, nStat);
        if (!pRecord)
            continue;
        const int nValue = sub_0000000140250EA0((Owner_140250EA0*)pEntry, nStat << 16, (Info_140250EA0*)pRecord);
        if (nValue <= 0)
            continue;
        Record_1401B7560* pLevels = sub_000000014006CD90(nVersion, nSkill);
        nTotal += nValue * (pLevels ? pLevels->nBase + (nLevel - 1) * pLevels->nPerLevel : 0);
    }
    return nTotal;
}
