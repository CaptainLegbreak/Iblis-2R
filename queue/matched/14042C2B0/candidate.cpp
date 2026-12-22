#include "D2Assert.h"

struct D2DataTablesStrc
{
    char unk0x00[0x11E8];
    void* pRecords_11E8;                    // 0x11E8
    int nRecords_11E8;                      // 0x11F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x16C - 0x107];
    int nSkillUseCounter;                   // 0x16C
};

struct SkillsTxt_14042C2B0
{
    short nSkillId;                         // 0x00
};

struct Skill_14042C2B0
{
    SkillsTxt_14042C2B0* pSkillsTxt;        // 0x00
    Skill_14042C2B0* pNext;                 // 0x08
    char unk0x10[0x44 - 0x10];
    int nOwnerGUID;                         // 0x44
};

struct SkillList_14042C2B0
{
    Skill_14042C2B0* pFirstSkill;           // 0x00
    Skill_14042C2B0* pLeftSkill;            // 0x08
    Skill_14042C2B0* pRightSkill;           // 0x10
    Skill_14042C2B0* pUsedSkill;            // 0x18
};

struct Path
{
    char pad[0xBF];
    unsigned char fieldBF;                  // 0xBF
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad4[0x34];
    Path* path;                             // 0x38
    char pad40[0x100 - 0x40];
    SkillList_14042C2B0* pHolder;           // 0x100
    char pad108[0x12C - 0x108];
    int dwOwnerGUID;                        // 0x12C
};

struct ModeChange
{
    int slot;                               // 0x00
    int value;                              // 0x04
    D2UnitStrc* unit;                       // 0x08
    unsigned long long target;              // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char state;                    // 0x20
    unsigned char field21;
    unsigned short field22;
    unsigned field24;
    unsigned long long field28;             // 0x28
};

void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc*, ModeChange*, int);   // 0x00000001403E4A40
// iblis: differs this caller returns its integer result.

inline Skill_14042C2B0* FindOwnSkill_14042C2B0(SkillList_14042C2B0* pList, int nSkillId)
{
    for (Skill_14042C2B0* pSkill = pList->pFirstSkill; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            return pSkill;
    }
    return nullptr;
}

inline D2DataTablesStrc* GetDataTables_14042C2B0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Starts a skill (mode 14) on a unit at a target: marks the unit's own copy of the skill as the one in use, stamps the
// unit with the game's next use counter, and hands the mode change on.
// 0x000000014042C2B0
int sub_000000014042C2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long nTarget)
{
    if (nSkillId < 0 || nSkillId >= GetDataTables_14042C2B0(pGame->nItemsTxtVersion)->nRecords_11E8)
        return 0;

    ModeChange tChange;
    sub_00000001403E5120(pUnit, 0xE, &tChange);

    int nCounter = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    pGame->nSkillUseCounter = nCounter;

    D2_ASSERT(pUnit);
    SkillList_14042C2B0* pList = pUnit->pHolder;
    if (pList)
    {
        Skill_14042C2B0* pSkill;
        for (pSkill = pList->pFirstSkill; pSkill; pSkill = pSkill->pNext)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
                goto found;
        }
        pSkill = nullptr;
    found:
        pList->pUsedSkill = pSkill;
    }
    pUnit->dwOwnerGUID = nCounter;

    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->path)
        pUnit->path->fieldBF = 0;

    tChange.target = nTarget;
    tChange.x = 0;
    tChange.y = 0;
    return sub_00000001403E4A40(pGame, &tChange, 0);
}
