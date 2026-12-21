// Finds the slot of the skill table bound to a skill, owner and hand; skills 219 and 220 count as 359 in the
// expansion layout. Returns -1 when none is.
struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270
    char aData[0x1C];
};
extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330
extern Object_14014E270 g_0000000141E124F0[32];   // 0x0000000141E124F0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
int sub_000000014014E2A0();   // 0x000000014014E2A0

struct SkillSlot_1401501D0
{
    int nSkillId;       // 0x00
    int nOwner;         // 0x04
    bool bLeft;         // 0x08
};

inline const SkillSlot_1401501D0* GetSlot_1401501D0(int nSlot)
{
    const Object_14014E270* pEntry = !g_0000000141EBE4B7 ? &g_0000000141E12330[nSlot] : &g_0000000141E124F0[sub_000000014014E2A0() + nSlot];
    return (const SkillSlot_1401501D0*)pEntry->aData;
}

// 0x00000001401501D0
int sub_00000001401501D0(bool bLeft, int nSkillId, int nOwner)
{
    if (nSkillId == -1)
        return -1;
    if (g_0000000141EBE4B7 && (unsigned int)(nSkillId - 0xDB) <= 1)
        nSkillId = 0x167;
    int i = 0;
    do
    {
        const SkillSlot_1401501D0* pSlot = GetSlot_1401501D0(i);
        if (pSlot->nSkillId == nSkillId && pSlot->nOwner == nOwner && pSlot->bLeft == bLeft)
            return i;
    } while (++i < 16);
    return -1;
}
