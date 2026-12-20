#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

struct D2SkillsTxt_1401CBC30
{
    short wSkillId;                         // 0x00
};

struct D2SkillStrc_1401CBC30
{
    D2SkillsTxt_1401CBC30* pSkillsTxt;      // 0x00
    char unk0x08[0x14 - 0x08];
    unsigned int dwFlags;                   // 0x14
};

struct Skills_1401CBC30
{
    char unk0x00[0x18];
    D2SkillStrc_1401CBC30* pCurrent;        // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int dwAnimMode;                         // 0x0C
    char unk0x10[0x100 - 0x10];
    Skills_1401CBC30* pSkills;              // 0x100
    char unk0x108[0x1BD - 0x108];
    uint8_t nVersion;                       // 0x1BD
};

void sub_00000001401D23B0(D2UnitStrc* pUnit, int nValue, int nFlags);   // 0x00000001401D23B0
void sub_00000001401D4B30(D2UnitStrc* pUnit, int nValue, int nFlags);   // 0x00000001401D4B30

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER };

static __forceinline int InSequenceMode_1401CBC30(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_PLAYER:
        return pUnit->dwAnimMode == 18;
    case UNIT_MONSTER:
        return pUnit->dwAnimMode == 14;
    }
    return 0;
}

// While the unit plays a sequence, passes nValue to the handler that the current skill's function (0x43 or 0x4C)
// names; the 0x43 handler only when the skill's first flag is set.
// 0x00000001401CBC30
void sub_00000001401CBC30(D2UnitStrc* pUnit, int nValue)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return;
    D2SkillStrc_1401CBC30* pSkill = pUnit->pSkills->pCurrent;
    if (!pSkill || !InSequenceMode_1401CBC30(pUnit))
        return;
    Record_1401B7560* pRecord = sub_000000014006CD90(pUnit->nVersion, pSkill->pSkillsTxt->wSkillId);
    if (!pRecord)
        return;
    switch (*reinterpret_cast<const short*>(pRecord->aData + 0x4E))
    {
    case 0x43:
        if (pSkill->dwFlags & 1)
            sub_00000001401D4B30(pUnit, nValue, 0);
        break;
    case 0x4C:
        sub_00000001401D23B0(pUnit, nValue, 0);
        break;
    }
}
