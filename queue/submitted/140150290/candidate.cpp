// Returns the skill id bound to a slot of the skill table; in the expansion layout a slot bound to skill 359 resolves
// to 219 when the player's own copy of that skill has a level, else to 220.
struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270
    char aData[0x1C];
};
extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330
extern Object_14014E270 g_0000000141E124F0[32];   // 0x0000000141E124F0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_000000014014E2A0();   // 0x000000014014E2A0

struct SkillsTxt_140150290
{
    unsigned short wSkillId;                // 0x00
};
struct Skill_140150290
{
    SkillsTxt_140150290* pSkillsTxt;        // 0x00
    Skill_140150290* pNextSkill;            // 0x08
    char pad10[0x30];
    int nSkillLevel;                        // 0x40
    int nOwnerGUID;                         // 0x44
};
struct SkillList_140150290
{
    Skill_140150290* pFirstSkill;           // 0x00
};
struct Player_140150290
{
    char pad000[0x100];
    SkillList_140150290* pSkills;           // 0x100
};
Player_140150290* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs the player unit viewed only through its skill list at +0x100

inline Skill_140150290* GetSkill_140150290(Player_140150290* pUnit, int nSkillId, int nOwnerGUID)
{
    if (pUnit->pSkills)
    {
        for (Skill_140150290* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->wSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
                return pSkill;
        }
    }
    return nullptr;
}

// 0x0000000140150290
int sub_0000000140150290(int nSlot)
{
    const Object_14014E270* pEntry = !g_0000000141EBE4B7 ? &g_0000000141E12330[nSlot] : &g_0000000141E124F0[sub_000000014014E2A0() + nSlot];
    int nSkillId = *(const int*)pEntry->aData;
    if (g_0000000141EBE4B7)
    {
        Player_140150290* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (pPlayer && nSkillId == 0x167)
        {
            Skill_140150290* pSkill = GetSkill_140150290(pPlayer, 0xDB, -1);
            if (pSkill && pSkill->nSkillLevel > 0)
                return 0xDB;
            return 0xDC;
        }
    }
    return nSkillId;
}
