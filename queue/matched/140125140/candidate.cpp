// Returns the skill id bound to a slot of the skill table; in the expansion layout a slot bound to skill 359 resolves
// to 219 when the player's own copy of that skill has a level, else to 220.
struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_0000000140122F80();   // 0x0000000140122F80

struct SkillsTxt_140125140
{
    unsigned short wSkillId;                // 0x00
};
struct Skill_140125140
{
    SkillsTxt_140125140* pSkillsTxt;        // 0x00
    Skill_140125140* pNextSkill;            // 0x08
    char pad10[0x38];
    int nSkillLevel;                        // 0x40
    int nOwnerGUID;                         // 0x44
};
struct SkillList_140125140
{
    Skill_140125140* pFirstSkill;           // 0x00
};
struct Player_140125140
{
    char pad000[0x100];
    SkillList_140125140* pSkills;           // 0x100
};
Player_140125140* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the player unit viewed only through its skill list at +0x100

inline Skill_140125140* GetSkill_140125140(Player_140125140* pUnit, int nSkillId, int nOwnerGUID)
{
    if (pUnit->pSkills)
    {
        for (Skill_140125140* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->wSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
                return pSkill;
        }
    }
    return nullptr;
}

// 0x0000000140125140
int sub_0000000140125140(int nSlot)
{
    const Object_140122F50* pEntry = !g_0000000141DCF25F ? &g_0000000141D230B0[nSlot] : &g_0000000141D23270[sub_0000000140122F80() + nSlot];
    int nSkillId = *(const int*)pEntry->aData;
    if (g_0000000141DCF25F)
    {
        Player_140125140* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (pPlayer && nSkillId == 0x167)
        {
            Skill_140125140* pSkill = GetSkill_140125140(pPlayer, 0xDB, -1);
            if (pSkill && pSkill->nSkillLevel > 0)
                return 0xDB;
            return 0xDC;
        }
    }
    return nSkillId;
}
