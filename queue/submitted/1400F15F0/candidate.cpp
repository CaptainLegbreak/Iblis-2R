#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Game_140291B00
{
    char unk0x00[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct Entry_140291B00
{
    short nSkill;                           // 0x00
    char unk0x02[0x38 - 0x02];
    int nValue;                             // 0x38
    char unk0x3C[0x8];
    int nLink;                              // 0x44
    char unk0x48[0x84 - 0x48];
    int n84;                                // 0x84
};

struct D2DataTablesStrc
{
    char unk0x00[0x1500];
    int* pLimit_1500;                     // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct D2UnitStrc;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402CADB0
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Skill_1400F15F0
{
    Entry_140291B00* pEntry;                // 0x00
};

// Whether the target is within the skill's range of the local player: writes the range at the skill's (clamped)
// level and the distance to the target.
// 0x00000001400F15F0
int sub_00000001400F15F0(Skill_1400F15F0* pSkill, D2UnitStrc* pTarget, int* pRange, int* pDistance)
{
    Game_140291B00* pPlayer = (Game_140291B00*)sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer || !pSkill || !pTarget)
        return 0;
    Entry_140291B00* pEntry = pSkill->pEntry;
    if (!pEntry)
        return 0;
    int nValue = ((Entry_140291B00*)pSkill)->nValue;
    if (((Entry_140291B00*)pSkill)->nLink == -1)
        nValue += sub_0000000140292180(pPlayer, (Entry_140291B00*)pSkill, 0);
    uint8_t nVersion = pPlayer->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int* pLimit = g_aDataTables[nVersion].pDataTables->pLimit_1500;
    int nClamped = nValue > 0 ? nValue : 0;
    if (nClamped >= *pLimit)
        nClamped = *(const volatile int*)pLimit;
    *pRange = sub_00000001402C1610(nVersion, (Object_1402019A0*)pPlayer, pEntry->n84, pEntry->nSkill, nClamped);
    *pDistance = UNITS_GetDistanceToOtherUnit((D2UnitStrc*)pPlayer, pTarget);
    if (*pDistance > *pRange)
        return 0;
    return 1;
}
