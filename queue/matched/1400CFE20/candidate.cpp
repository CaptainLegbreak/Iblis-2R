// MONSTER_UpdateFrame (Iblis-Codex 0x004AF4C0, Source/D2Client/UNIT/Monster.cpp): carries out a monster's skill on the
// action frame of its animation, and holds the animation of the skills that go on (inferno and the like).
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char _unk0x002[0x4E - 0x02];
    short wSrvDoFunc;                       // 0x4E
};

struct D2MonStats2Txt
{
    char _unk0x000[0x109];
    unsigned char nInfernoAnim;             // 0x109
    unsigned char nInfernoRollback;         // 0x10A
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char _unk0x008[0x14 - 0x08];
    int nFlags;                             // 0x14
};

struct D2SkillListStrc
{
    char _unk0x000[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2StatListExStrc
{
    char _unk0x000[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x020[0xB30 - 0x20];
    unsigned int StatFlags[1];              // 0xB30: one bit per states.txt row
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x008[0x28 - 0x08];
    D2SeedStrc tSeed;                       // 0x28
    char _unk0x030[0x5C - 0x30];
    int nCurrentFramePrecise;            // 0x5C
    int nPreviousFramePrecise;                // 0x60
    char _unk0x064[0x6A - 0x64];
    unsigned char n6A;             // 0x6A
    char _unk0x06B[0x88 - 0x6B];
    D2StatListExStrc* stats;          // 0x88
    char _unk0x090[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0: states.txt rows
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same objects, seen through the types this unit names
int sub_00000001400CB0B0(D2UnitStrc* pUnit, bool bFlag);   // 0x00000001400CB0B0
// iblis: differs the same objects, seen through the types this unit names
int sub_00000001401BA680(D2UnitStrc* pUnit);   // 0x00000001401BA680
// iblis: differs the same objects, seen through the types this unit names
D2MonStats2Txt* sub_000000014006CB50(unsigned char nDataSet, int nIndex);   // 0x000000014006CB50
// iblis: differs the same objects, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit) { return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr; }

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nDataSet)->nFlagCount)
        {
            D2StatListExStrc* pStatList = pUnit->stats;
            if (pStatList && pStatList->dwFlags < 0)
                return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
        }
        break;
    }
    return 0;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

inline void UNITS_SetFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->nCurrentFramePrecise = nFrame;
    pUnit->nPreviousFramePrecise = nFrame;
}

// 0x00000001400CFE20
void sub_00000001400CFE20(D2UnitStrc* pUnit)
{
    // non-original: the reference only settles the order of two instructions at the random roll
    D2UnitStrc*& rpUnit = pUnit;
    if (!rpUnit || rpUnit->dwUnitType != 1)
        return;
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(rpUnit);
    if (!pSkill)
        return;
    const int nDataSet = rpUnit->nDataSet;
    D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, pSkill->pSkillsTxt->nSkillId);
    if (!pSkillsTxt)
        return;

    int nFlags = pSkill->nFlags;
    int bCheckFrame = 1;
    if ((nFlags & 1) && sub_00000001400CB0B0(rpUnit, true))
    {
        if (pSkillsTxt->wSrvDoFunc != 0x43)
        {
            nFlags |= 2;
            pSkill->nFlags = nFlags;
        }
        sub_00000001401BA680(rpUnit);
        bCheckFrame = 0;
    }

    const unsigned char nActionFrame = rpUnit->n6A;
    if (nActionFrame == 4 || bCheckFrame && !(rpUnit->dwFlags & 0x40) && ((unsigned char)(nActionFrame - 1) <= 1 || nActionFrame == 3))
    {
        sub_00000001401BA680(rpUnit);
        return;
    }
    switch (pSkillsTxt->wSrvDoFunc)
    {
    case 0x5F:
    {
        D2MonStats2Txt* pMonStats2Txt = sub_000000014006CB50(nDataSet, rpUnit->dwClassId);
        if (!pMonStats2Txt)
            return;
        sub_00000001401BA680(rpUnit);
        if ((rpUnit->nCurrentFramePrecise >> 8) > pMonStats2Txt->nInfernoAnim)
            UNITS_SetFrame(rpUnit, pMonStats2Txt->nInfernoRollback << 8);
        return;
    }
    case 0x7E:
        sub_00000001401BA680(rpUnit);
        if ((rpUnit->nCurrentFramePrecise & ~0xFF) >= 0xC00)
            UNITS_SetFrame(rpUnit, 0x800);
        return;
    case 0x98:
    {
        D2MonStats2Txt* pMonStats2Txt = sub_000000014006CB50(nDataSet, rpUnit->dwClassId);
        if (pMonStats2Txt && STATES_CheckState(rpUnit, 12))
        {
            const int nFrame = rpUnit->nCurrentFramePrecise >> 8;
            if (nFrame >= pMonStats2Txt->nInfernoAnim)
                sub_00000001401BA680(rpUnit);
            if (nFrame >= pMonStats2Txt->nInfernoRollback)
                UNITS_SetFrame(rpUnit, ((int)(SEED_RollRandomNumber(&rpUnit->tSeed) & 3) + pMonStats2Txt->nInfernoRollback - 4) << 8);
        }
        return;
    }
    }
}
