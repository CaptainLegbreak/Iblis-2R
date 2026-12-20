#include "D2Assert.h"

struct D2SkillsTxt_140210FC0
{
    short nSkillId;                         // 0x00
};

struct D2Skill_140210FC0
{
    D2SkillsTxt_140210FC0* pSkillsTxt;      // 0x00
    D2Skill_140210FC0* pNextSkill;          // 0x08
    char pad10[0x28];
    int nSkillLevel;                        // 0x38
    char pad3C[8];
    int nOwnerGUID;                         // 0x44
};

struct Holder_140283FB0
{
    D2Skill_140210FC0* pFirstSkill;         // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0xF8];
    Holder_140283FB0* pHolder;              // 0x100
    char pad108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560
{
    char pad00[0x2C];
    unsigned char nClass;                   // 0x2C
    char pad2D[0x2EC - 0x2D];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11E8];
    Record_1401B7560* pRecords_11E8;        // 0x11E8
    unsigned long long nRecords_11F0;       // 0x11F0
    char unk0x11F8[0x1500 - 0x11F8];
    int* pTable_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern bool g_0000000141F6C9B8;   // 0x0000000141F6C9B8

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Record_1401B7560* GetRecord(unsigned char nVersion, int nId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nRecords_11F0)
        return &pDataTables->pRecords_11E8[nId];
    return nullptr;
}

inline D2Skill_140210FC0* GetSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (pUnit->pHolder)
    {
        for (D2Skill_140210FC0* pSkill = pUnit->pHolder->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
                return pSkill;
        }
    }
    return nullptr;
}

inline int GetMaxLevel(unsigned char nVersion)
{
    return *DATATBLS_GetDataTables(nVersion)->pTable_1500;
}

// 0x0000000140210FC0
bool sub_0000000140210FC0(D2UnitStrc* pUnit)
{
    if (g_0000000141F6C9B8)
        return true;

    D2_ASSERT(pUnit);
    unsigned char nVersion = pUnit->tableIndex;
    for (int i = 0; i < (int)DATATBLS_GetDataTables(nVersion)->nRecords_11F0; ++i)
    {
        Record_1401B7560* pRecord = GetRecord(nVersion, i);
        if (!pRecord || pRecord->nClass != (unsigned char)pUnit->dwClassId)
            continue;

        D2Skill_140210FC0* pSkill = GetSkill(pUnit, i, -1);
        if (!pSkill)
            continue;

        int nLevel = pSkill->nSkillLevel;
        if (nLevel < 0)
            nLevel = 0;
        if (nLevel >= GetMaxLevel(nVersion))
            nLevel = GetMaxLevel(nVersion);
        if (nLevel)
        {
            g_0000000141F6C9B8 = true;
            return true;
        }
    }
    return false;
}
