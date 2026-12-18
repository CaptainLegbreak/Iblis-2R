// 0x000000014018D5B0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): adjusts an aim point for a skill's missile: the skill's server missile (+0x66),
// or for the attack skill (or when 0x1403B7490 says so) the weapon's missile type, goes with the skill level to
// 0x1403BCDB0, which moves the point (passed as whole numbers). Nothing without a Skills.txt record or a needed weapon.
// A member: the object in rcx is not used.

struct D2UnitStrc;
struct D2SkillStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x66];
    short nSrvMissile;                               // +0x66
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490
D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000
int ITEMS_GetMissileType(D2UnitStrc* pItem);   // 0x0000000140371B60
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID); // 0x000000014033DCD0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs this caller passes the third argument as a 32-bit value (lea r8d, [r9 + 1]); an unsigned char gives mov r8b, 1
void sub_00000001403BCDB0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissile, int nSkillLevel, int* pX, int* pY);   // 0x00000001403BCDB0

// 0x000000014018D5B0
void sub_000000014018D5B0(void* pUnused, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nOwnerGUID, float* pX, float* pY)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    int nMissile = pSkillsTxtRecord->nSrvMissile;
    if (nMissile == -1 && (nSkillId != 0 || sub_00000001403B7490(pUnit)))
    {
        D2UnitStrc* pWeapon = sub_000000014034B000(pUnit);
        if (!pWeapon)
        {
            return;
        }

        nMissile = ITEMS_GetMissileType(pWeapon);
    }

    const int nSkillLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, SKILLS_GetSkillById(pUnit, nSkillId, nOwnerGUID), 1, 0);
    int nX = (int)*pX;
    int nY = (int)*pY;
    sub_00000001403BCDB0(pUnit, pTarget, nMissile, nSkillLevel, &nX, &nY);
    *pX = (float)nX;
    *pY = (float)nY;
}
