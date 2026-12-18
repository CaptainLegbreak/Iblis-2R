// 0x0000000140149190  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): the default distance of the skill a player's controller slot holds (twin of the
// maximum distance, 0x1401493A0): the skill entry's distance (+0x08), unless the entry scales it by the skill
// (+0x10): then, for skill 0x84 only, the skill's +0x84 calculation at its current level (capped by the entry's
// +0x14 level when set and not told to skip the cap), as a float; any other skill configured so fails the
// verification at line 1773 (the distance is kept).
#include "D2Assert.h"

using Size = unsigned long long;

struct D2SkillStrc;
struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0
bool sub_000000014013FA40(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x000000014013FA40

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    int dwCalc84;                                    // +0x84
};

struct D2ControllerSlotStrc
{
    unsigned char _unk0x00[0x24];
    int nSkillId;                                    // +0x24
    int nOwnerGUID;                                  // +0x28
    unsigned char _unk0x2C[0x8C];
};

struct ControllerSkillEntry
{
    char _unk0x000[0x8];
    float fDefaultDistance;                          // +0x08
    char _unk0x00C[0x4];
    bool bScaledDefaultDistance;                     // +0x10
    char _unk0x011[0x3];
    int nMaxLevel;                                   // +0x14
    char _unk0x018[0x10];
    float fMaxDistance;                              // +0x28
    char _unk0x02C[0x4];
    bool bScaledMaxDistance;                         // +0x30
    char _unk0x031[0x1DF];
};

struct ControllerSkillVector
{
    ControllerSkillEntry* pData;                     // +0x00
    Size nSize;                                      // +0x08

    const ControllerSkillEntry& operator[](Size n) const;
};

// 0x0000000140142690
inline const ControllerSkillEntry& ControllerSkillVector::operator[](Size n) const
{
    if (n >= nSize)
    {
        if ([&n, this](...) -> bool
        {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
            return D2_ReportSizeComparison(&site, &n, &nSize);
        }())
            __debugbreak();
    }
    return pData[n];
}

struct D2ControllerSlotArray
{
    D2ControllerSlotStrc aSlots[8];

    __forceinline D2ControllerSlotStrc& operator[](Size n)
    {
        if (!(n < 8))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 8;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aSlots[n];
    }
};

struct ControllerManager
{
    unsigned char _unk0x0000[0x1950];
    D2ControllerSlotArray tSlots;                    // +0x1950
    unsigned char _unk0x1F10[0x26E8 - 0x1F10];
    ControllerSkillVector tSkills;                   // +0x26E8
};

unsigned int sub_000000014009A820(D2UnitStrc* pUnit);   // 0x000000014009A820
// iblis: differs the slot index is unsigned (this caller zero-extends it for the array index)
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID); // 0x000000014033DCD0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the caller passes 1 as a 32-bit value (lea r8d, [r9 + 1]), not a byte
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160

// 0x0000000140149190
float sub_0000000140149190(ControllerManager* pManager, D2UnitStrc* pPlayer, bool bNoLevelCap)
{
    D2ControllerSlotArray& tSlots = pManager->tSlots;
    const D2ControllerSlotStrc& tSlot = tSlots[sub_000000014009A820(pPlayer)];
    const ControllerSkillVector& tSkills = pManager->tSkills;
    const float fDefaultDistance = tSkills[tSlot.nSkillId].fDefaultDistance;
    if (!tSkills[tSlot.nSkillId].bScaledDefaultDistance)
    {
        return fDefaultDistance;
    }

    const int nSkillId = tSlot.nSkillId;
    const unsigned char nDataSet = UNITS_GetDataSet(pPlayer);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return fDefaultDistance;
    }

    int nLevel = sub_000000014033D1E0_GetSkillLevel(pPlayer, SKILLS_GetSkillById(pPlayer, tSlot.nSkillId, tSlot.nOwnerGUID), 1, 0);
    if (!bNoLevelCap && tSkills[tSlot.nSkillId].nMaxLevel >= 0 && nLevel > tSkills[tSlot.nSkillId].nMaxLevel)
    {
        nLevel = tSkills[tSlot.nSkillId].nMaxLevel;
    }

    if (tSlot.nSkillId != 0x84)
    {
        if ([&](...) -> bool
        {
#line 1773 "D2Client\\src\\Game\\ControllerManager.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"The skill %i is not configured to use useSkillScaledValueAsDefaultDist. Speak with an engineer to look into setting this skill up.\"", "Verification Failed", "BC_VERIFY: false" };
            return sub_000000014013FA40(&site, "The skill %i is not configured to use useSkillScaledValueAsDefaultDist. Speak with an engineer to look into setting this skill up.", &tSlot.nSkillId);
        }())
            __debugbreak();
    }
    else
    {
        const unsigned int nCalc = pSkillsTxtRecord->dwCalc84;
        const unsigned char nCalcDataSet = UNITS_GetDataSet(pPlayer);
        return static_cast<float>(sub_00000001403B5160(nCalcDataSet, pPlayer, nCalc, 0x84, nLevel));
    }

    return fDefaultDistance;
}
