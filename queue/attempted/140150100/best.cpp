// Clears a slot of the skill table when it holds a skill: no skill, no owner, the default binding; outside the
// expansion layout the server is told (message 0x48).
struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270
    char aData[0x1C];
};
extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330
extern Object_14014E270 g_0000000141E124F0[32];   // 0x0000000141E124F0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
int sub_000000014014E2A0();   // 0x000000014014E2A0
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId); // 0x00000001401488E0

struct Binding_140150100
{
    int nType;          // 0x00
    int nKey;           // 0x04
    int nMod1;          // 0x08
    int nMod2;          // 0x0C
};

struct SkillSlot_140150100
{
    int nSkillId;       // 0x00
    int nOwner;         // 0x04
    bool bLeft;         // 0x08
    Binding_140150100 tBinding;   // 0x0C
};

inline SkillSlot_140150100* GetSlot_140150100(int nSlot)
{
    Object_14014E270* pEntry = !g_0000000141EBE4B7 ? &g_0000000141E12330[nSlot] : &g_0000000141E124F0[sub_000000014014E2A0() + nSlot];
    return (SkillSlot_140150100*)pEntry->aData;
}

// 0x0000000140150100
void sub_0000000140150100(int nSlot)
{
    if (GetSlot_140150100(nSlot)->nSkillId == -1)
        return;
    SkillSlot_140150100* pSlot = GetSlot_140150100(nSlot);
    Binding_140150100 tBinding = { 4, 0xFF, 0, 0 };
    pSlot->nSkillId = -1;
    pSlot->nOwner = -1;
    pSlot->bLeft = true;
    pSlot->tBinding = tBinding;
    if (!g_0000000141EBE4B7)
        sub_00000001401488E0(0x48, nSlot << 16 | 0xFFFF, -1);
}
