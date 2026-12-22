#include "D2Assert.h"
// Charges a unit the mana for using a skill: nothing for a used skill some item grants (owner not -1), nothing when
// the cost is not positive or the unit has less mana than it. The charge goes into the game's ring of 16 recent
// charges (one per frame window), taking back the entry it overwrites, then the mana is taken off.
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_0000000140295CA0(unsigned char nVersion, int nSkillId, int nLevel);   // 0x0000000140295CA0

struct Settings_077F30
{
    char pad0[0x0C];
    unsigned int nFrame;                    // 0x0C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Tables
{
    char a[0x2D0];
    int stateCount;
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}

struct ManaCharge_1401B9300
{
    int nAmount;                            // 0x00
    unsigned int nFrame;                    // 0x04
    bool bActive;                           // 0x08
};
struct ManaHistory_1401B9300
{
    ManaCharge_1401B9300 aCharges[16];      // 0x00
    int nNext;                              // 0xC0
    unsigned int nFirstFrame;               // 0xC4
};
struct Game_1401B9300
{
    char unk0x000[0x218];
    ManaHistory_1401B9300* pManaHistory;    // 0x218
};
struct SkillsTxt_1401B9300
{
    short nSkillId;                         // 0x00
};
struct Skill_1401B9300
{
    SkillsTxt_1401B9300* pSkillsTxt;        // 0x00
    char unk0x08[0x3C];
    int nOwner;                             // 0x44
};
struct Skills_1401B9300
{
    char unk0x00[0x18];
    Skill_1401B9300* used;                  // 0x18
};
struct Stats_1401B9300
{
    char unk0x000[0x1C];
    int flags;                              // 0x1C
    char unk0x020[0xB1C];
    unsigned int stateFlags;                // 0xB3C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char gap04[0x0C];
    Game_1401B9300* pGame;                  // 0x10
    char gap18[0x70];
    StatList* stats;                        // 0x88
    char gap90[0x70];
    Skills_1401B9300* pHolder;              // 0x100
    char gap108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0

inline bool HasMove_1401B9300(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (GetTables(u->tableIndex)->stateCount > 0x72)
        {
            Stats_1401B9300* s = (Stats_1401B9300*)u->stats;
            return s ? (s->flags < 0 ? (s->stateFlags & 0x40000) != 0 : false) : false;
        }
    default:
        return false;
    }
}
inline int GetStat_1401B9300(D2UnitStrc* pUnit, int nStat)
{
    if (!HasMove_1401B9300(pUnit))
    {
        StatList* pStats = pUnit->stats;
        if (pStats)
        {
            StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->tableIndex, nStat);
            if (pRecord)
                return sub_0000000140250F10(pStats, nStat << 16, pRecord);
        }
    }
    return 0;
}

// 0x00000001401B9300
void sub_00000001401B9300(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2_ASSERT(pUnit);
    Skill_1401B9300* pUsed = pUnit->pHolder ? pUnit->pHolder->used : nullptr;
    if (pUsed && pUsed->pSkillsTxt->nSkillId == nSkillId && pUsed->nOwner != -1)
        return;
    const int nCost = sub_0000000140295CA0(pUnit->tableIndex, nSkillId, nLevel);
    if (nCost <= 0)
        return;
    if (GetStat_1401B9300(pUnit, 8) < nCost)
        return;
    ManaHistory_1401B9300* pHistory = pUnit->pGame->pManaHistory;
    if (g_0000000141E11688->nFrame < pHistory->nFirstFrame)
        return;
    ManaCharge_1401B9300* pCharge = &pHistory->aCharges[pHistory->nNext];
    if (pCharge->bActive)
    {
        sub_00000001402544F0(pUnit, 8, -pCharge->nAmount);
        pCharge->bActive = false;
    }
    pCharge->nAmount = -nCost;
    pCharge->nFrame = g_0000000141E11688->nFrame;
    pCharge->bActive = true;
    pHistory->nNext = (pHistory->nNext + 1) % 16;
    sub_00000001402544F0(pUnit, 8, -nCost);
}
