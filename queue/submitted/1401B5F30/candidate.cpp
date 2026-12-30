#include "D2Assert.h"

struct D2SkillsTxt
{
    char pad000[0x24];
    unsigned char aFlags[4];                // 0x024
    char pad028[0x4C];
    short wAuraStat[1];                     // 0x074
    char pad076[0x2A];
    short wAuraState;                       // 0x0A0
    char pad0A2[0xC0];
    short wTargetOverlay;                   // 0x162
    short wTargetSound;                     // 0x164
};
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x298];
    int nStates;                            // 0x0298
    char pad029C[0xFC4];
    int nStats;                             // 0x1260
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatRecord_1401B5F30;
struct StatList_1401B5F30;
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* sub_000000014006C8A0(D2UnitStrc* pUnit);   // 0x000000014006C8A0
// iblis: differs this unit declares it on its own view of the same types
StatList_1401B5F30* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs this unit declares it on its own view of the same types
StatRecord_1401B5F30* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
// iblis: differs this unit declares it on its own view of the same types
int sub_000000014020BB00(StatList_1401B5F30* pList, int nStat, StatRecord_1401B5F30* pRecord);   // 0x000000014020BB00
// iblis: differs this unit declares it on its own view of the same types
void GFX_AddUnitOverlay(D2UnitStrc* pUnit, int nOverlay, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7);   // 0x00000001400CAD10
// iblis: differs this unit declares it on its own view of the same types
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

static __forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { return !pUnit ? 0 : pUnit->nVersion; }
static __forceinline D2DataTablesStrc* DataTablesGetInstance(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
static __forceinline int DataTablesGetNumStates(unsigned char nVersion) { return DataTablesGetInstance(nVersion)->nStates; }
static __forceinline int DataTablesGetNumStats(unsigned char nVersion) { return DataTablesGetInstance(nVersion)->nStats; }
static __forceinline int STATLIST_GetStat(unsigned char nVersion, StatList_1401B5F30* pList, int nStat, unsigned short nLayer)
{
    StatRecord_1401B5F30* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pList, (nStat << 16) + nLayer, pRecord);
}
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Shows an assassin's charge-up skill on its target: the overlay and the sound go with the number of charges, 1 to 3.
// 0x00000001401B5F30
int sub_00000001401B5F30(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    D2SkillsTxt* pSkill = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkill)
        return 0;
    D2UnitStrc* pTarget = sub_000000014006C8A0(pUnit);
    if (!pTarget)
        return 0;
    int nOverlay = 0;
    int nSound = 0;
    int nCharges = 0;
    StatList_1401B5F30* pList = nullptr;
    if (!(pSkill->aFlags[0] & 4))
    {
        nOverlay = pSkill->wTargetOverlay;
        nSound = pSkill->wTargetSound;
    }
    else if (!(pSkill->wAuraState >= 0 && pSkill->wAuraState < DataTablesGetNumStates(nVersion)))
    {
        nOverlay = pSkill->wTargetOverlay;
        nSound = pSkill->wTargetSound;
    }
    else if (!(pSkill->wAuraStat[0] >= 0 && pSkill->wAuraStat[0] < DataTablesGetNumStats(nVersion)))
    {
        nOverlay = pSkill->wTargetOverlay;
        nSound = pSkill->wTargetSound;
    }
    else
    {
        pList = sub_000000014020EC20(pUnit, pSkill->wAuraState);
        if (!pList)
        {
            nOverlay = pSkill->wTargetOverlay;
            nSound = pSkill->wTargetSound;
        }
        else
        {
            nCharges = STATLIST_GetStat(nVersion, pList, pSkill->wAuraStat[0], 0);
            nCharges = MIN(MAX(nCharges, 1), 3) - 1;
            nOverlay = pSkill->wTargetOverlay + nCharges;
            nSound = pSkill->wTargetSound + nCharges;
        }
    }
    GFX_AddUnitOverlay(pTarget, nOverlay, 2, 0, 0, 0, 0);
    SOUNDINST_PlaySound(nSound, pUnit, nullptr, nullptr, false);
    return 1;
}
