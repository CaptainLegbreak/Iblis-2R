#include "D2Assert.h"
// Charges a unit the mana for using a skill: nothing for a used skill some item grants (owner not -1), nothing when
// the cost is not positive or the unit has less mana than it. The charge goes into the game's ring of 16 recent
// charges (one per frame window), taking back the entry it overwrites, then the mana is taken off.
struct StatList;
struct StatRecord;
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_000000014024ECE0(unsigned char nVersion, int nSkillId, int nLevel);   // 0x000000014024ECE0

struct Settings_077F30
{
    char pad0[0x0C];
    unsigned int nFrame;                    // 0x0C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Tables
{
    char a[0x298];
    int stateCount;
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}

struct ManaCharge_140181E70
{
    int nAmount;                            // 0x00
    unsigned int nFrame;                    // 0x04
    bool bActive;                           // 0x08
};
struct ManaHistory_140181E70
{
    ManaCharge_140181E70 aCharges[16];      // 0x00
    int nNext;                              // 0xC0
    unsigned int nFirstFrame;               // 0xC4
};
struct Game_140181E70
{
    char unk0x000[0x218];
    ManaHistory_140181E70* pManaHistory;    // 0x218
};
struct SkillsTxt_140181E70
{
    short nSkillId;                         // 0x00
};
struct Skill_140181E70
{
    SkillsTxt_140181E70* pSkillsTxt;        // 0x00
    char unk0x08[0x44];
    int nOwner;                             // 0x44
};
struct Skills_140181E70
{
    char unk0x00[0x18];
    Skill_140181E70* used;                  // 0x18
};
struct Stats_140181E70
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
    Game_140181E70* pGame;                  // 0x10
    char gap18[0x70];
    StatList* stats;                        // 0x88
    char gap90[0x70];
    Skills_140181E70* pHolder;              // 0x100
    char gap108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
void sub_000000014020E6B0(D2UnitStrc* unit, int stat, int amount);   // 0x000000014020E6B0


inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int STATLIST_CheckState(Stats_140181E70* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->flags & 0x80000000))
        return 0;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1 << (nState & 31))) != 0;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        break;
    }
    if (nState < 0 || nState >= GetTables(pUnit->tableIndex)->stateCount)
        return 0;
    if (!pUnit)
        return 0;
    return STATLIST_CheckState((Stats_140181E70*)pUnit->stats, nState);

}

inline int GetStat_140181E70(D2UnitStrc* pUnit, int nStat)
{
    if (!STATES_CheckState(pUnit, 0x72))
    {
        StatList* pStats = pUnit->stats;
        if (pStats)
        {
            StatRecord* pRecord = (StatRecord*)sub_00000001400DD5D0(pUnit->tableIndex, nStat);
            if (pRecord)
                return sub_000000014020BB70(pStats, nStat << 16, pRecord);
        }
    }
    return 0;
}

// 0x0000000140181E70
void sub_0000000140181E70(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2_ASSERT(pUnit);
    Skill_140181E70* pUsed = pUnit->pHolder ? pUnit->pHolder->used : nullptr;
    if (pUsed && pUsed->pSkillsTxt->nSkillId == nSkillId && pUsed->nOwner != -1)
        return;
    const int nCost = sub_000000014024ECE0(pUnit->tableIndex, nSkillId, nLevel);
    if (nCost <= 0)
        return;
    if (GetStat_140181E70(pUnit, 8) < nCost)
        return;
    ManaHistory_140181E70* pHistory = pUnit->pGame->pManaHistory;
    if (g_0000000141D22448->nFrame < pHistory->nFirstFrame)
        return;
    ManaCharge_140181E70* pCharge = &pHistory->aCharges[pHistory->nNext];
    if (pCharge->bActive)
    {
        sub_000000014020E6B0(pUnit, 8, -pCharge->nAmount);
        pCharge->bActive = false;
    }
    pCharge->nAmount = -nCost;
    pCharge->nFrame = g_0000000141D22448->nFrame;
    pCharge->bActive = true;
    pHistory->nNext = (pHistory->nNext + 1) % 16;
    sub_000000014020E6B0(pUnit, 8, -nCost);
}
