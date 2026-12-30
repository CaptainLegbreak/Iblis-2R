#include "D2Assert.h"

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x40 - 0x10];
    int nSkillLevel;                        // 0x40
    char _unk0x44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    char _unk0x50[0x54 - 0x50];
    int bExcludeFromHighest;                // 0x54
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
    char _unk0x00[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object under the type this unit uses
struct Event_1400CF410;
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, Event_1400CF410* pEvent);   // 0x00000001400CF410
// iblis: differs the same object under the type this unit uses
void MONSTER_HandleMonsterCommand(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
void sub_00000001400D8320(int nType, D2UnitStrc* pUnit, void* pRequest, int nFlags);   // 0x00000001400D8320
// iblis: differs the same object under the type this unit uses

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

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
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
__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    if (nClass < 0 || nClass >= 8)
        nClass = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nClass];
}
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel = SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0) + nLevel;
    nLevel = D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion(pUnit), 0));
    return nLevel;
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

inline D2SkillStrc* SKILLS_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    for (D2SkillStrc* pSkill = pList->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
inline int SKILLS_GetSkillLevelById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    return SKILLS_GetSkillLevel(pUnit, SKILLS_GetSkill(pUnit, nSkillId, nOwnerGUID), 1);
}

// Has a unit attack a target with its plain attack, by the client's function for players, monsters or objects.
// 0x0000000140184CF0
int sub_0000000140184CF0(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2SkillArgsStrc tArgs = {};
    tArgs.nOwnerGUID = -1;
    tArgs.nTargetType = !pTarget ? 6 : pTarget->dwUnitType;
    tArgs.nTargetGUID = UNITS_GetUnitGUID(pTarget);
    tArgs.nLevel = SKILLS_GetSkillLevelById(pUnit, 0, -1);

    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400D8320(22, pUnit, &tArgs, 1);
        break;
    case 1:
        MONSTER_HandleMonsterCommand(22, pUnit, &tArgs, 0);
        break;
    case 2:
        sub_00000001400CF410(22, pUnit, reinterpret_cast<Event_1400CF410*>(&tArgs));
        break;
    }
    return 1;
}
