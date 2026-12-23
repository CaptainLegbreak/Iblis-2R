#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char unk0x02[0x62];
    unsigned char nPassiveType;             // 0x064
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nMode;                              // 0x10
    char unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xFC];
    D2SkillListStrc* pSkills;               // 0x100
};
struct StatList;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250EA0

inline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    return pRecord ? sub_0000000140250EA0(pStatList, nStat << 16 | nLayer, pRecord) : 0;
}

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DamageStrc
{
    char unk0x00[0x4];
    unsigned short wResultFlags;            // 0x04
};
struct D2DataTablesStrc
{
    char unk0x000[0x458];
    short* pStates;                         // 0x458
    long long nStates;                      // 0x460
    char unk0x468[0xD88];
    int nPassiveSkillLimit;              // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
struct Unit_140254A60;
struct Entry_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140448800(D2GameStrc* pGame, D2UnitStrc* pUnit, StatList* pStatList, D2DamageStrc* pDamage);   // 0x0000000140448800
void sub_0000000140448AE0(D2UnitStrc* pUnit, StatList* pStatList, D2DamageStrc* pDamage);   // 0x0000000140448AE0
void sub_0000000140448DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, StatList* pStatList, D2DamageStrc* pDamage);   // 0x0000000140448DD0

// Lets each active state in the table act on a hit: the skill that gave the state says how.
// 0x0000000140449360
void sub_0000000140449360(D2GameStrc* pGame, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    if (!pDamage || !(pDamage->wResultFlags & 1))
        return;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    const short* pState = pDataTables->pStates;
    const short* pEnd = pState + pDataTables->nStates;
    for (; pState != pEnd; ++pState)
    {
        const int nState = *pState;
        if (!sub_000000014029D380(pUnit, nState))
            continue;
        StatList* pStatList = reinterpret_cast<StatList*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
        if (!pStatList)
            continue;
        const int nSkillId = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, 0x15E, 0);
        if (nSkillId <= 0 || nSkillId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPassiveSkillLimit)
            continue;
        D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
        if (!pSkillsTxt)
            continue;
        switch (pSkillsTxt->nPassiveType)
        {
        case 2:
            sub_0000000140448800(pGame, pUnit, pStatList, pDamage);
            break;
        case 3:
            sub_0000000140448AE0(pUnit, pStatList, pDamage);
            break;
        case 4:
            sub_0000000140448DD0(pGame, pUnit, pStatList, pDamage);
            break;
        }
    }
}
