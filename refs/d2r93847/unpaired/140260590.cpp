// ProcessAbilitiesBVT.cpp: asserts the test player's stat 5 is 0 and its skill 6 is at level 1.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
struct D2UnitGUIDStrc
{
    int nValue;
};

D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, D2UnitGUIDStrc tOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF, not lea from the skill id), as at 0x140438A70's callers
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned char nValue, int nUnused);   // 0x000000014033D1E0
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0

// 0x0000000140260590
void sub_0000000140260590(void* pTest)
{
#line 327 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98DB0, 5, 0) == 0);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(g_0000000142A98DB0, 6, D2UnitGUIDStrc{ -1 });
#line 329 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(sub_000000014033D1E0_GetSkillLevel(g_0000000142A98DB0, pSkill, 0, 0) == 1);
}
