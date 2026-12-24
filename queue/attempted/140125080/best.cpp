// Finds the slot of the skill table bound to a skill, owner and hand; skills 219 and 220 count as 359 in the
// expansion layout. Returns -1 when none is.
struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
int sub_0000000140122F80();   // 0x0000000140122F80

struct SkillSlot_140125080
{
    int nSkillId;       // 0x00
    int nOwner;         // 0x04
    bool bLeft;         // 0x08
};

inline const SkillSlot_140125080* GetSlot_140125080(int nSlot)
{
    const Object_140122F50* pEntry = !g_0000000141DCF25F ? &g_0000000141D230B0[nSlot] : &g_0000000141D23270[sub_0000000140122F80() + nSlot];
    return (const SkillSlot_140125080*)pEntry->aData;
}

// 0x0000000140125080
int sub_0000000140125080(bool bLeft, int nSkillId, int nOwner)
{
    if (nSkillId == -1)
        return -1;
    if (g_0000000141DCF25F && (unsigned int)(nSkillId - 0xDB) <= 1)
        nSkillId = 0x167;
    int i = 0;
    do
    {
        const SkillSlot_140125080* pSlot = GetSlot_140125080(i);
        if (pSlot->nSkillId == nSkillId && pSlot->nOwner == nOwner && pSlot->bLeft == bLeft)
            return i;
    } while (++i < 16);
    return -1;
}
