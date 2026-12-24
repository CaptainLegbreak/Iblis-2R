// Clears a slot of the skill table when it holds a skill: no skill, no owner, the default binding; outside the
// expansion layout the server is told (message 0x48).
struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
int sub_0000000140122F80();   // 0x0000000140122F80
void sub_0000000140120D50(unsigned char nMessage, int nArg, int nUnitId); // 0x0000000140120D50

struct Binding_140124DE0
{
    int nType;          // 0x00
    int nKey;           // 0x04
    int nMod1;          // 0x08
    int nMod2;          // 0x0C
};

struct SkillSlot_140124DE0
{
    int nSkillId;       // 0x00
    int nOwner;         // 0x04
    bool bLeft;         // 0x08
    Binding_140124DE0 tBinding;   // 0x0C
};

inline SkillSlot_140124DE0* GetSlot_140124DE0(int nSlot)
{
    Object_140122F50* pEntry = !g_0000000141DCF25F ? &g_0000000141D230B0[nSlot] : &g_0000000141D23270[sub_0000000140122F80() + nSlot];
    return (SkillSlot_140124DE0*)pEntry->aData;
}

// 0x0000000140124DE0
void sub_0000000140124DE0(int nSlot)
{
    if (GetSlot_140124DE0(nSlot)->nSkillId == -1)
        return;
    SkillSlot_140124DE0* pSlot = GetSlot_140124DE0(nSlot);
    Binding_140124DE0 tBinding = { 4, 0xFF, 0, 0 };
    pSlot->nSkillId = -1;
    pSlot->nOwner = -1;
    pSlot->bLeft = true;
    pSlot->tBinding = tBinding;
    if (!g_0000000141DCF25F)
        sub_0000000140120D50(0x48, nSlot << 16 | 0xFFFF, -1);
}
