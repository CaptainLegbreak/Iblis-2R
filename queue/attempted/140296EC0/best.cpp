#include "D2Assert.h"

struct MonsterData_140296EC0
{
    char unk0x00[0x1A];
    unsigned short nFlags;                  // 0x1A
    char unk0x1C[0x0E];
    short nSuperUniqueId;                   // 0x2A
};

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    char unk0x08[0x08];
    MonsterData_140296EC0* pMonsterData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Skill_140296EC0
{
    char unk0x00[0xA0];
    short nSkillId;                         // 0xA0
};

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nSkillsRecords;                     // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct MonStatsRecord_1402BBF90
{
    char unk0x00[0x0C];
    unsigned int nCalc;                     // 0x0C
    char unk0x10[0x64];
    int nSkill;                             // 0x74
    char unk0x78[0x00];
};

struct Record_1402B5C00
{
    char unk0x00[0x0C];
    int nDisabled;                          // 0x0C
};

struct Unit;
int sub_0000000140255080(Unit* p);   // 0x0000000140255080
bool sub_0000000140284120(Unit* pUnit, bool p1, bool p2, bool p3, bool p4);   // 0x0000000140284120
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId);   // 0x00000001402BBF90
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId);   // 0x00000001402BC010
int sub_00000001402C20E0(unsigned char version, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int calc);   // 0x00000001402C20E0

static inline MonStatsRecord_1402BBF90* GetMonRecord(D2UnitStrc* pUnit)
{
    if (pUnit->nUnitType == 1)
    {
        MonsterData_140296EC0* pData = pUnit->pMonsterData;
        if (pData && (pData->nFlags & 2))
            return sub_00000001402BC010(pUnit->nVersion, pData->nSuperUniqueId);
        return sub_00000001402BBF90(pUnit->nVersion, (short)pUnit->nClassId);
    }
    return nullptr;
}

static inline unsigned short GetMonFlags(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->nUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nFlags;
    return 0;
}

// Whether the monster can use the skill on the other unit.
// 0x0000000140296EC0
bool sub_0000000140296EC0(unsigned char nVersion, D2UnitStrc* pOther, D2UnitStrc* pUnit, Skill_140296EC0* pSkill, int nFlags)
{
    if (!pSkill)
        return false;
    short nSkillId = pSkill->nSkillId;
    if (nSkillId < 0)
        return false;
    D2_ASSERT(pOther && pOther->nVersion >= 1 && pOther->nVersion <= 3);
    if (nSkillId >= g_0000000141E14C40[pOther->nVersion].pDataTables->nSkillsRecords)
        return false;
    if (!pUnit || pUnit->nUnitType != 1)
        return false;
    if (sub_0000000140255080((Unit*)pUnit))
        return false;
    if (pUnit->nUnitType != 1 || (GetMonFlags(pUnit) & 0x600))
        return false;
    MonStatsRecord_1402BBF90* pRecord = GetMonRecord(pUnit);
    if (!pRecord || pRecord->nSkill == -1)
        return false;
    if (pUnit->nUnitType == 1)
    {
        Record_1402B5C00* pEntry = sub_00000001402B5C00(pUnit->nVersion, pUnit->nVersion != 1, pUnit->nClassId);
        if (pEntry && pEntry->nDisabled)
            return false;
    }
    if (!sub_0000000140284120((Unit*)pUnit, true, false, false, false))
        return false;
    if ((nFlags & 1) && !sub_00000001402C20E0(nVersion, pUnit, pOther, pRecord->nCalc))
        return false;
    return true;
}
