#include "D2Assert.h"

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
    char pad08[0x38 - 0x08];
    int nSkillLevel;                        // 0x38
    char pad3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    int nCharges;                           // 0x48
};

struct D2SkillListStrc
{
    char pad00[0x18];
    D2SkillStrc* pRightSkill;               // 0x18
};

struct StatList;
struct StatRecord;
struct Record_1400F94C0;

struct Unit
{
    int type;                               // 0x00
    char pad04[0x88 - 0x04];
    StatList* pStatList;                    // 0x88
    char pad90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x128 - 0x108];
    unsigned int dwFlags2;                  // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char pad00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180
Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

// Returns whether a player can use its right skill now: charged skills need a charge left, others need the mana the
// skill costs at its level.
// 0x00000001403AEA20
int sub_00000001403AEA20(Unit* pUnit)
{
    if (pUnit && pUnit->type == 0)
    {
        int nMana = 0;
        if (!pUnit->pSkills)
            return 0;

        D2SkillStrc* pSkill = pUnit->pSkills->pRightSkill;
        if (!pSkill)
            return 0;

        if (pSkill->nOwnerGUID != -1)
        {
            if (pSkill->nCharges <= 0)
                return 0;
        }
        else
        {
            D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
            if (!pSkillsTxt)
                return 0;

            int nLevel = pSkill->nSkillLevel;
            nLevel += sub_0000000140292180((Game_140291B00*)pUnit, (Entry_140291B00*)pSkill, 0);
            uint8_t nVersion = pUnit->tableIndex;
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            int* pLimit = g_aDataTables[nVersion].pDataTables->pLimit_1500;
            int nClamped = nLevel > 0 ? nLevel : 0;
            if (nClamped >= *pLimit)
                nClamped = *(const volatile int*)pLimit;
            int nLevelIndex = nClamped - 1 < 0 ? 0 : nClamped - 1;
            int nManaCost = (nLevelIndex * pSkillsTxt->wLvlMana + pSkillsTxt->wMana) << pSkillsTxt->nManaShift;

            if (pSkillsTxt->wSrvDoFunc != 0x74 || !(pUnit->dwFlags2 & 8))
            {
                if (StatList* pStatList = pUnit->pStatList)
                {
                    if (Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, 8))
                        nMana = sub_0000000140250F10(pStatList, 0x80000, (StatRecord*)pRecord);
                }

                if (nMana < nManaCost)
                    return 0;
            }
        }
    }
    return 1;
}
