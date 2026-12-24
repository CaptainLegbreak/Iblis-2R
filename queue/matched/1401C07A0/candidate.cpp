struct Unit;
struct SkillDesc
{
    short nSkillId; // 0x00
    char pad[0x282];
    unsigned char element; // 0x284
};
struct Object_1401B5340;
int sub_000000014024CAB0(unsigned char version, Object_1401B5340* unit, int id, int level); // 0x000000014024CAB0
int sub_000000014024C5B0(unsigned char, Unit*, int, int, int);                              // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char, Unit*, int, int, int);                              // 0x000000014024C840

// Adds a skill's elemental damage at the given level to a minimum and a maximum (poison over its whole length) and
// gives the text color of the element.
// 0x00000001401C07A0
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor)
{ int* k_pColor = pColor;
    int& nColor = *(int*)&pColor; nColor = 2;
    int nMin;
    int nMax;
    if (pSkill->element == 5)
    {
        int nLength = sub_000000014024CAB0(nVersion, (Object_1401B5340*)pUnit, pSkill->nSkillId, nLevel);
        *k_pColor = nColor;
        nMin = sub_000000014024C5B0(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) * nLength >> 8;
        nMax = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) * nLength >> 8;
    }
    else
    {
        nMin = sub_000000014024C5B0(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) >> 8;
        nMax = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkill->nSkillId, nLevel, 1) >> 8;
    }
    if (k_pColor)
    {
        switch (pSkill->element)
        {
        case 1:
            nColor = 1;
            break;
        case 2:
            nColor = 9;
            break;
        case 3:
        case 4:
            nColor = 3;
            break;
        case 5:
            nColor = 2;
            break;
        default:
            goto add;
        }
        *k_pColor = nColor;
    }
add:
    *pMin += nMin;
    *pMax += nMax;
}
