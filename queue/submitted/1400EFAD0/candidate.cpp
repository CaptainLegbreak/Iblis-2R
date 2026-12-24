#include "D2Assert.h"

struct SkillsTxt_1400EFAD0
{
    short nSkillId;                         // 0x00
};

struct Skill_1400EFAD0
{
    SkillsTxt_1400EFAD0* pSkillsTxt;        // 0x00
    char _unk0x08[0xC];
    unsigned int dwFlags;                   // 0x14
    char _unk0x18[0x2C];
    int nState;                             // 0x44
};

struct SkillList_1400EFAD0
{
    char _unk0x00[0x18];
    Skill_1400EFAD0* pUsedSkill;            // 0x18
};

struct Unit_1400EFAD0
{
    int nUnitType;                          // 0x00
    char _unk0x04[0xFC];
    SkillList_1400EFAD0* pSkills;           // 0x100
    char _unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    char _unk0x128[0x95];
    unsigned char nDataVersion;             // 0x1BD
};

// A data record; the short at +0x4E is its type.
struct Record_1401B7560
{
    char aData[0x2EC];
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
bool sub_0000000140074CC0(Unit_1400EFAD0* pUnit, unsigned int* pValue);   // 0x0000000140074CC0
int sub_00000001401BA680(Unit_1400EFAD0* pUnit);   // 0x00000001401BA680
// iblis: differs the unit as this unit lays it out (skill list at +0x100, flags at +0x124, version at +0x1BD)
void sub_00000001401D1810(Unit_1400EFAD0* pUnit, Skill_1400EFAD0* pSkill);   // 0x00000001401D1810
// iblis: differs the unit and skill as this unit lays them out
int sub_0000000140292180(Unit_1400EFAD0* pUnit, Skill_1400EFAD0* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs called with a unit and its skill in use here
extern unsigned int g_0000000141EC1638;   // 0x0000000141EC1638

static __forceinline Skill_1400EFAD0* GetUsedSkill_1400EFAD0(Unit_1400EFAD0* pUnit)
{
    if (pUnit->pSkills)
        return pUnit->pSkills->pUsedSkill;
    return nullptr;
}

// Updates the flags of the unit's skill in use (0x8000 while the timer allows it, 2 with bit 1) and refreshes it.
// 0x00000001400EFAD0
void sub_00000001400EFAD0(Unit_1400EFAD0* pUnit, int bQuiet)
{
    D2_ASSERT(pUnit);
    Skill_1400EFAD0* pSkill = GetUsedSkill_1400EFAD0(pUnit);
    if (!pSkill)
        return;

    unsigned int nFlags = pSkill->dwFlags;
    unsigned int nValue = 0;
    bool bReady = sub_0000000140074CC0(pUnit, &nValue) ? g_0000000141EC1638 >= nValue : false;
    nFlags = bReady ? nFlags | 0x8000 : nFlags;
    nFlags = (nFlags & 1) ? nFlags | 2 : nFlags;
    pSkill->dwFlags = nFlags;

    if (nFlags & 0x8000)
    {
        Skill_1400EFAD0* pUsed = GetUsedSkill_1400EFAD0(pUnit);
        if (pUsed)
        {
            int nSkillId = pUsed->pSkillsTxt->nSkillId;
            if (pUsed->nState == -1)
                sub_0000000140292180(pUnit, pUsed, 0);
            D2_ASSERT(pUnit->nDataVersion >= 1 && pUnit->nDataVersion <= 3);
            Record_1401B7560* pRecord = sub_000000014006CD90(pUnit->nDataVersion, nSkillId);
            if (pRecord)
            {
                switch (*(short*)&pRecord->aData[0x4E])
                {
                case 0x4D:
                case 0x4E:
                    sub_00000001401D1810(pUnit, pUsed);
                    break;
                }
            }
        }
    }

    int bUpdate = nFlags & 1;
    bool bShow = !bQuiet && !(pUnit->dwFlagEx & 0x40);
    if (bUpdate || bShow)
        sub_00000001401BA680(pUnit);
}
