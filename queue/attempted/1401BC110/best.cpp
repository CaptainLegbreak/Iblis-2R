#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x08 - 0x04];
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x100 - 0x0C];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillArgsStrc
{
    long long n00;                          // 0x00
    int nOwnerGUID;                         // 0x08
    int n0C;                                // 0x0C
    int nTargetType;                        // 0x10
    int n14;                                // 0x14
    unsigned int nTargetGUID;               // 0x18
    int n1C;                                // 0x1C
    int nLevel;                             // 0x20
    int n24;                                // 0x24
    long long n28;                          // 0x28
    long long n30;                          // 0x30
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
void sub_00000001400E6AC0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400E6AC0
void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0
void sub_00000001400EFC40(int nType, D2UnitStrc* pUnit, void* pRequest, int nFlags);   // 0x00000001400EFC40

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, short nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        {
            return pSkill;
        }
    }
    return nullptr;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
    {
        const int nBonus = sub_0000000140292180(pUnit, pSkill, 0);
        nLevel = nLevel + nBonus;
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

inline unsigned int UNITS_GetUnitGUID(const D2UnitStrc* pUnit)
{
    unsigned int nUnitGUID = 0xFFFFFFFF;
    if (pUnit)
    {
        nUnitGUID = pUnit->dwUnitId;
    }
    return nUnitGUID;
}

inline int SKILLS_GetSkillLevelById(D2UnitStrc* pUnit, short nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (pUnit->pSkills)
    {
        for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            {
                return SKILLS_GetSkillLevel(pUnit, pSkill, 1);
            }
        }
    }
    return 0;
}

// Has a unit attack a target with its plain attack, by the client's function for players, monsters or objects.
// 0x00000001401BC110
int sub_00000001401BC110(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2SkillArgsStrc tArgs = {};
    tArgs.nOwnerGUID = -1;
    tArgs.nTargetType = !pTarget ? 6 : pTarget->dwUnitType;
    tArgs.nTargetGUID = UNITS_GetUnitGUID(pTarget);
    tArgs.nLevel = SKILLS_GetSkillLevelById(pUnit, 0, -1);

    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400EFC40(22, pUnit, &tArgs, 1);
        break;
    case 1:
        sub_00000001400D1BF0(22, pUnit, &tArgs, 0);
        break;
    case 2:
        sub_00000001400E6AC0(22, pUnit, &tArgs, 0x100);
        break;
    }
    return 1;
}
