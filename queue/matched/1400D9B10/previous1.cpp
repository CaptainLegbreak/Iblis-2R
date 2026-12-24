#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Game_14024AAB0
{
    char unk0x00[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_14024AAB0
{
    short nSkill;                           // 0x00
    char unk0x02[0x40 - 0x2];
    int nValue;                             // 0x40
    char unk0x3C[0x8];
    int nLink;                              // 0x4C
    char unk0x48[0x84 - 0x50];
    int n84;                                // 0x84
};

struct D2DataTablesStrc
{
    char unk0x00[0x14E0];
    int* pLimit_1500;                     // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pGame, Entry_14024AAB0* pEntry, int nFlags);   // 0x000000014024B130

struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
struct D2UnitStrc;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402818C0
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Skill_1400D9B10
{
    Entry_14024AAB0* pEntry;                // 0x00
};

// Whether the target is within the skill's range of the local player: writes the range at the skill's (clamped)
// level and the distance to the target.
// 0x00000001400D9B10
int sub_00000001400D9B10(Skill_1400D9B10* pSkill, D2UnitStrc* pTarget, int* pRange, int* pDistance)
{
    Game_14024AAB0* pPlayer = (Game_14024AAB0*)sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || !pSkill || !pTarget)
        return 0;
    Entry_14024AAB0* pEntry = pSkill->pEntry;
    if (!pEntry)
        return 0;
    int nValue = ((Entry_14024AAB0*)pSkill)->nValue;
    if (((Entry_14024AAB0*)pSkill)->nLink == -1)
        nValue += SKILLS_GetBonusSkillLevel(pPlayer, (Entry_14024AAB0*)pSkill, 0);
    uint8_t nVersion = pPlayer->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int* pLimit = g_aDataTables[nVersion].pDataTables->pLimit_1500;
    int nClamped = nValue > 0 ? nValue : 0;
    if (nClamped >= *pLimit)
        nClamped = *(const volatile int*)pLimit;
    *pRange = sub_000000014028D240(nVersion, (Object_1401B5340*)pPlayer, pEntry->n84, pEntry->nSkill, nClamped);
    *pDistance = UNITS_GetDistanceToOtherUnit((D2UnitStrc*)pPlayer, pTarget);
    if (*pDistance > *pRange)
        return 0;
    return 1;
}
