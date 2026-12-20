#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2SkillsTxt_14028F960
{
    short nSkillId;                         // 0x00
};

struct Skill
{
    D2SkillsTxt_14028F960* pSkillsTxt;      // 0x00
    Skill* pNextSkill;                      // 0x08
    char pad10[0x34];
    int nOwnerGUID;                         // 0x44
};

struct SkillList_14028F960
{
    Skill* pFirstSkill;                     // 0x00
    Skill* pLeftSkill;                      // 0x08
    Skill* pRightSkill;                     // 0x10
};

struct Unit
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0xF8];
    SkillList_14028F960* pSkills;           // 0x100
    char pad108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_140078690
{
    char pad00[0xB2];
    short nSkills[10];                      // 0xB2
    char padC6[0xD4 - 0xC6];
};
Record_140078690* sub_0000000140078690(uint8_t nVersion, int nId);   // 0x0000000140078690
Skill* sub_000000014028FD60(Unit* pUnit, int nId);   // 0x000000014028FD60
void sub_0000000140290290(Unit* pUnit, int nId, unsigned int nValue);   // 0x0000000140290290
void sub_0000000140290350(Unit* pUnit, int nId, unsigned int nValue);   // 0x0000000140290350

struct D2DataTablesStrc
{
    char unk0x00[0x11F0];
    int nRecords_11F0;                      // 0x11F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Skill* GetSkill(Unit* pUnit, int nSkillId, int nOwnerGUID)
{
    if (pUnit->pSkills)
    {
        for (Skill* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
                return pSkill;
        }
    }
    return nullptr;
}

// Gives the unit its class's starting skills (attack and up to ten more) unless it has them, then the default
// left and right skills.
// 0x000000014028F960
void sub_000000014028F960(Unit* pUnit)
{
    D2_ASSERT(pUnit);

    if (!GetSkill(pUnit, 0, -1))
    {
        Record_140078690* pRecord = sub_0000000140078690(pUnit->nVersion, pUnit->dwClassId);
        if (!pRecord)
            return;

        sub_000000014028FD60(pUnit, 0);
        int i = 0;
        for (short* pSkillIds = pRecord->nSkills; i < 10; ++i, ++pSkillIds)
        {
            short nSkillId = *pSkillIds;
            if (nSkillId >= 0 && nSkillId < DATATBLS_GetDataTables(pUnit->nVersion)->nRecords_11F0)
                sub_000000014028FD60(pUnit, nSkillId);
        }
    }

    if (!pUnit->pSkills->pLeftSkill)
        sub_0000000140290290(pUnit, 0, -1);
    if (!pUnit->pSkills->pRightSkill)
        sub_0000000140290350(pUnit, 0, -1);
}
