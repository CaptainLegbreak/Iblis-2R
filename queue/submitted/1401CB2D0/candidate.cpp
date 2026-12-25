// SKILLDESC_AddAttackInfo (Iblis-Codex 0x004EDDD0, Source/D2Client/UI/SkillDesc.cpp): the attack lines of a skill's
// description. In the classic mode the element's damage range alone; otherwise the element's length, its damage, the
// physical damage and the attack rating bonus.
struct D2UnitStrc;
struct SkillDesc
{
    short nSkillId;                         // 0x00
    char pad[0x282];
    unsigned char element;                  // 0x284
};

struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

int sub_000000014024CAB0(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nLevel);   // 0x000000014024CAB0
int SKILLS_GetMinElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C840
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
void sub_00000001401C1960(char* szOutput, unsigned short wPrefix, int nMin, int nMax, unsigned char nSign, bool bSpace);   // 0x00000001401C1960
void sub_00000001401C1650(char* szOutput, unsigned short wPrefix, unsigned short wSuffix, int nValue, bool bSign);   // 0x00000001401C1650
void sub_00000001401C0C60(char* szOut, unsigned short wLabel, int nValue, bool bPlus);   // 0x00000001401C0C60
void sub_00000001401CA690(unsigned char nVersion, D2UnitStrc* pUnit, char* szOutput, int nSkillId, SkillDesc* pSkillDesc, int nSkillLevel, unsigned short wLabel);   // 0x00000001401CA690
void SKILLDESC_AddPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, char* szOutput, int nSkillId, int nUnused, int nSkillLevel, int nArg7, int nArg8);   // 0x00000001401CA740

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
// SKILLDESC_GetElemDamage (0x1401C07A0) without its color.
inline void SKILLDESC_GetElemDamage(unsigned char nVersion, D2UnitStrc* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax)
{
    if (pSkill->element == 5)
    {
        const int nLength = sub_000000014024CAB0(nVersion, pUnit, pSkill->nSkillId, nLevel);
        *pMin = SKILLS_GetMinElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) * nLength >> 8;
        *pMax = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) * nLength >> 8;
    }
    else
    {
        *pMin = SKILLS_GetMinElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) >> 8;
        *pMax = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) >> 8;
    }
}

inline void SKILLDESC_AddElemDuration(unsigned char nVersion, char* szText, SkillDesc* pSkillDesc, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nLength = sub_000000014024CAB0(nVersion, pUnit, nSkillId, nSkillLevel);
    if (!nLength)
        return;

    switch (pSkillDesc->element)
    {
    case 4:
        sub_00000001401C0C60(szText, 0x10A9, nLength, false);
        break;
    case 5:
        sub_00000001401C0C60(szText, 0x10AA, nLength, false);
        break;
    }
}

inline void SKILLDESC_AddToHit(char* szText, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nToHit = SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel);
    if (nToHit)
        sub_00000001401C1650(szText, 0x10A6, 0x10B3, nToHit, true);
}

// 0x00000001401CB2D0
void sub_00000001401CB2D0(unsigned char nVersion, D2UnitStrc* pUnit, char* szText, int nSkillId, SkillDesc* pSkillDesc, int nSkillLevel)
{
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1)
    {
        int nMin;
        int nMax;
        SKILLDESC_GetElemDamage(nVersion, pUnit, pSkillDesc, nSkillLevel, &nMin, &nMax);
        sub_00000001401C1960(szText, 0x10A0, nMin, nMax, 0, false);
        return;
    }

    SKILLDESC_AddElemDuration(nVersion, szText, pSkillDesc, pUnit, nSkillId, nSkillLevel);
    sub_00000001401CA690(nVersion, pUnit, szText, nSkillId, pSkillDesc, nSkillLevel, 0);
    SKILLDESC_AddPhysDamage(nVersion, pUnit, szText, nSkillId, 0, nSkillLevel, 0, 0);
    SKILLDESC_AddToHit(szText, pUnit, nSkillId, nSkillLevel);
}
