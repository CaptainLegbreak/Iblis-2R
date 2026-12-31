// SKILLDESC_GetFullDamageRange
// The damage range of a skill's description: its physical damage, the share of the weapon's damage it uses and its elemental
// damage, which for poison is multiplied by the length. Follows the Debug build's 0x1408548D0.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C6880
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24C - 0x02];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
int SKILLS_GetMinPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024C1C0
int SKILLS_GetMinElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C840
int sub_000000014024CAB0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024CAB0

inline int SKILLDESC_GetETypeColor(int nEType)
{
    switch (nEType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 4:
        return 3;
    case 3:
        return 3;
    case 5:
        return 2;
    default:
        return 0;
    }
}

inline void SKILLDESC_GetFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
{
    SKILLDESC_GetWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, nArg5, nArg6, pSkill, nRatio, pItem);
    SKILLDESC_GetElementalDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, pSkill);
}

inline void SKILLDESC_AddWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nSrcDam, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (nSrcDam != 0)
    {
        int nMin = 0;
        int nMax = 0;
        SKILLDESC_GetFullWeaponDamage(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 128, pItem);
        *pMinDamage += nMin * nSrcDam / 128;
        *pMaxDamage += nMax * nSrcDam / 128;
    }
}

// __restrict on the two range pointers, proof: the image has exactly two calls of this function, 0x1401C6B2A (in 0x1401C6AB0)
// and 0x1401C6C3A (in 0x1401C6BA0). Each passes the addresses of two of its own int locals that it has just set to 0 and
// whose addresses it hands to nobody else before the call, so the skills.txt record, the unit, the skill, the text colour
// and this function's own locals, which are all it reads or writes besides, can't overlap them, and the two locals are
// separate objects. The function's address is never taken: no other rel32 or pointer in the image holds it, only its .pdata
// entry. The Release link knew this and reads the skill's id before it adds to *pMinDamage.
// 0x00000001401C6880
void SKILLDESC_GetFullDamageRange(unsigned char nVersion, SkillsTxt_1401C6880* pSkillsTxtRecord, int*& pColor, D2UnitStrc* pUnit, int* __restrict pMinDamage, int* __restrict pMaxDamage, D2SkillStrc* pSkill, int nSkillLevel)
{
    int nSrcDam = pSkillsTxtRecord->nSrcDam;
    *pColor = SKILLDESC_GetETypeColor(pSkillsTxtRecord->nEType);
    SKILLDESC_AddWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, nSrcDam, pSkill, nullptr);
    *pMinDamage += SKILLS_GetMinPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    *pMaxDamage += SKILLS_GetMaxPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    if (pSkillsTxtRecord->nEType == 5)
    {
        const int nLength = sub_000000014024CAB0(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel);
        const int nMinElem = SKILLS_GetMinElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1);
        const int nMaxElem = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1);
        *pMinDamage += nMinElem * nLength >> 8;
        *pMaxDamage += nMaxElem * nLength >> 8;
    }
    else
    {
        *pMinDamage += SKILLS_GetMinElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
        *pMaxDamage += SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
    }
}
