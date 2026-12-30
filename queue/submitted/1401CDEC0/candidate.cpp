#include "D2Assert.h"

struct D2SkillsTxt_1401CDEC0
{
    short nSkillId;                         // 0x00
};

struct D2Skill_1401CDEC0
{
    D2SkillsTxt_1401CDEC0* pSkillsTxt;      // 0x00
    D2Skill_1401CDEC0* pNextSkill;          // 0x08
    char pad10[0x30];
    int nSkillLevel;                        // 0x38
    char pad3C[8];
    int nOwnerGUID;                         // 0x44
};

struct Holder_14023D010
{
    D2Skill_1401CDEC0* pFirstSkill;         // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0xF8];
    Holder_14023D010* pHolder;              // 0x100
    char pad108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560
{
    char pad00[0x2C];
    unsigned char nGroup;                   // 0x2C
    char pad2D[0x2EC - 0x2D];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11b0];
    Record_1401B7560* pRecords_11E8;        // 0x11E8
    unsigned long long nRecords_11F0;       // 0x11F0
    char unk0x11F8[0x320];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern bool g_0000000141E7D738;   // 0x0000000141E7D738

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

inline D2Skill_1401CDEC0* GetSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (pUnit->pHolder)
    {
        for (D2Skill_1401CDEC0* pSkill = pUnit->pHolder->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
                return pSkill;
        }
    }
    return nullptr;
}

struct ExperienceRow
{
    int aMaxLevels[9];                      // 0x00
};
struct ExperienceTable
{
    ExperienceRow* pRows;                   // 0x00
    unsigned long long nRows;               // 0x08
    __forceinline ExperienceRow& operator[](unsigned long long n) { return pRows[n]; }
};
__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nGroup)
{
    if (nGroup < 0 || nGroup >= 8)
        nGroup = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nGroup];
}
inline unsigned char UNITS_GetVersion2(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->tableIndex; }
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
inline int GetSkillLevel(D2UnitStrc* pUnit, D2Skill_1401CDEC0* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(!pUnit ? (unsigned char)0 : pUnit->tableIndex, 0));
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
// 0x00000001401CDEC0
bool sub_00000001401CDEC0(D2UnitStrc* pUnit)
{
    if (g_0000000141E7D738)
        return true;

    unsigned char nVersion = UNITS_GetVersion(pUnit);
    for (int i = 0; i < (int)DATATBLS_GetDataTables(nVersion)->nRecords_11F0; ++i)
    {
        Record_1401B7560* pRecord = GetRecord(nVersion, i);
        if (!pRecord || pRecord->nGroup != (unsigned char)UNITS_GetClassId(pUnit))
            continue;

        D2Skill_1401CDEC0* pSkill = GetSkill(pUnit, i, -1);
        if (!pSkill)
            continue;

        if (GetSkillLevel(pUnit, pSkill))
        {
            g_0000000141E7D738 = true;
            return true;
        }
    }
    return false;
}
