#include "D2Assert.h"
#include "D2R/SkillLevel.h"

typedef unsigned char uint8_t;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct D2SkillsTxt
{
    char pad000[0x4E];
    short wSrvDoFunc;                       // 0x4E
    char pad050[0x228 - 0x50];
    uint8_t nManaShift;                     // 0x228
    char pad229;
    short wMana;                            // 0x22A
    short wLvlMana;                         // 0x22C
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char pad08[0x40 - 0x8];
    int nSkillLevel;                        // 0x40
    char pad3C[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    int nChargesLeft;                           // 0x50
};

struct D2SkillListStrc
{
    char pad00[0x18];
    D2SkillStrc* pUsedSkill;               // 0x18
};

struct StatList;
struct StatRecord;
struct Record_1400DD5D0;

struct Unit
{
    int type;                               // 0x00
    char pad04[0x88 - 0x4];
    StatList* stats;                    // 0x88
    char pad90[0x100 - 0x90];
    D2SkillListStrc* pPath;               // 0x100
    char pad108[0x128 - 0x108];
    unsigned int secondaryFlags;                  // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char pad00[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pGame, Entry_14024AAB0* pEntry, int nFlags);   // 0x000000014024B130
Record_1400DD5D0* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline int GetMana(uint8_t nVersion, StatList* pStatList)
{
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, 8);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, 0x80000, (StatRecord*)pRecord);
}

// Returns whether a player can use the skill it has in use now: charged skills need a charge left, others need the mana the
// skill costs at its level.
// 0x0000000140362D10
int sub_0000000140362D10(Unit* pUnit)
{
    if (pUnit && pUnit->type == 0)
    {
        if (!pUnit->pPath)
            return 0;

        D2SkillStrc* pSkill = pUnit->pPath->pUsedSkill;
        if (!pSkill)
            return 0;

        if (pSkill->nOwnerGUID != -1)
        {
            if (pSkill->nChargesLeft <= 0)
                return 0;
        }
        else
        {
            D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
            if (!pSkillsTxt)
                return 0;

            int nLevel = pSkill->nSkillLevel;
            nLevel += SKILLS_GetBonusSkillLevel((Game_14024AAB0*)pUnit, (Entry_14024AAB0*)pSkill, 0);
            uint8_t nVersion = pUnit->tableIndex;
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            const int nClamped = SKILLS_CapSkillLevel(nLevel, g_aDataTables[nVersion].pDataTables);
            int nLevelIndex = nClamped - 1 < 0 ? 0 : nClamped - 1;
            int nManaCost = (nLevelIndex * pSkillsTxt->wLvlMana + pSkillsTxt->wMana) << pSkillsTxt->nManaShift;

            if (pSkillsTxt->wSrvDoFunc != 0x74 || !(pUnit->secondaryFlags & 8))
            {
                if (GetMana(nVersion, pUnit->stats) < nManaCost)
                    return 0;
            }
        }
    }
    return 1;
}
