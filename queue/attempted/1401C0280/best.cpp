#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_1400DD5D0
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
    Record_1400DD5D0* pRecords_1368;        // 0x1290
    unsigned long long nRecords_1368;       // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

struct D2UnitStrc
{
    char unk0x000[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_14020EC20;
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_0000000141DD2314;   // 0x0000000141DD2314
struct Unit_14020EC20;
struct Owner_14020BB00;
struct Info_14020BB00;

uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nId);   // 0x000000014020EC20
Record_1400DD5D0* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(Owner_14020BB00* pOwner, int nKey, Info_14020BB00* pInfo);   // 0x000000014020BB00
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

__forceinline int GetStat(Entry_14020EC20* pEntry, uint8_t nVersion, int nStat, int nLayer)
{
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00((Owner_14020BB00*)pEntry, (nStat << 16) | nLayer, (Info_14020BB00*)pRecord);
}

// The player's total of a stat that its skills grant: for each skill the player has with a level, the skill's
// stat value times its base plus per-level amount.
// 0x00000001401C0280
int sub_00000001401C0280()
{
    D2UnitStrc* pUnit = (D2UnitStrc*)sub_000000014006B290(g_0000000141DD2314);
    if (!pUnit)
        return 0;
    const uint8_t nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int nTotal = 0;
    D2DataTablesSlotStrc* pSlot = &g_0000000141D259C0[nVersion];
    short* pId = pSlot->pDataTables->pSkillIds;
    short* pEnd = pId + pSlot->pDataTables->nSkillIds;
    for (; pId != pEnd; ++pId)
    {
        const int nId = *pId;
        if (!sub_0000000140255660(pUnit, nId))
            continue;
        Entry_14020EC20* pEntry = sub_000000014020EC20((Unit_14020EC20*)pUnit, nId);
        if (!pEntry)
            continue;
        Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, 0x15E);
        if (!pRecord)
            continue;
        const int nSkill = sub_000000014020BB00((Owner_14020BB00*)pEntry, 0x15E0000, (Info_14020BB00*)pRecord);
        if (nSkill <= 0 || nSkill >= (int)pSlot->pDataTables->nRecords_11F0)
            continue;
        Record_1401B7560* pSkill = sub_0000000140067390(nVersion, nSkill);
        if (!pSkill)
            continue;
        pRecord = sub_00000001400DD5D0(nVersion, 0x15F);
        if (!pRecord)
            continue;
        const int nLevel = sub_000000014020BB00((Owner_14020BB00*)pEntry, 0x15F0000, (Info_14020BB00*)pRecord);
        if (nLevel <= 0 || pSkill->nKind != 1)
            continue;
        const short sStat = pSkill->nStat;
        if (sStat < 0)
            continue;
        const int nStat = sStat;
        if (nStat >= (int)pSlot->pDataTables->nRecords_1368)
            continue;
        pRecord = sub_00000001400DD5D0(nVersion, nStat);
        if (!pRecord)
            continue;
        const int nValue = sub_000000014020BB00((Owner_14020BB00*)pEntry, nStat << 16, (Info_14020BB00*)pRecord);
        if (nValue <= 0)
            continue;
        Record_1401B7560* pLevels = sub_0000000140067390(nVersion, nSkill);
        nTotal += nValue * (pLevels ? pLevels->nBase + (nLevel - 1) * pLevels->nPerLevel : 0);
    }
    return nTotal;
}
