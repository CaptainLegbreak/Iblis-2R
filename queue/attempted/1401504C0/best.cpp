struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270
    char aData[0x1C];
};
extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330
extern Object_14014E270 g_0000000141E124F0[32];   // 0x0000000141E124F0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_0000000141ED9FF0;   // 0x0000000141ED9FF0
int sub_000000014014E2A0();   // 0x000000014014E2A0
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
int sub_0000000140150290(int nSlot);   // 0x0000000140150290
bool sub_00000001401503B0(int nId, bool bFirst, int nOwnerId);   // 0x00000001401503B0

// A skill slot: the skill id, the owner and which hand it goes to.
struct Slot_1401504C0
{
    int nSkillId;                           // 0x00
    int nOwnerId;                           // 0x04
    bool bLeft;                             // 0x08
};

static __forceinline const Object_14014E270& GetEntry(int nSlot)
{
    return g_0000000141EBE4B7 ? g_0000000141E124F0[sub_000000014014E2A0() + nSlot] : g_0000000141E12330[nSlot];
}
static __forceinline int GetSkillId(int nSlot) { return *(const int*)(GetEntry(nSlot).aData + 0); }
static __forceinline int GetOwnerId(int nSlot) { return *(const int*)(GetEntry(nSlot).aData + 4); }
static __forceinline unsigned char GetLeft(int nSlot) { return *(const unsigned char*)(GetEntry(nSlot).aData + 8); }

static __forceinline const Slot_1401504C0* GetSlot(int nSlot)
{
    const Object_14014E270* pEntry = g_0000000141EBE4B7 ? &g_0000000141E124F0[sub_000000014014E2A0() + nSlot] : &g_0000000141E12330[nSlot];
    return (const Slot_1401504C0*)pEntry->aData;
}

// Puts the skill of a slot on a hand (or clears it), unless the slot is empty or one of two panels is open; remembers
// the slot for the right hand.
// 0x00000001401504C0
bool sub_00000001401504C0(int nSlot, bool bClear)
{
    if (GetSkillId(nSlot) == -1)
        return false;
    if (sub_00000001400A03E0(9) || sub_00000001400A03E0(0x1F))
        return false;
    int nSkillId = sub_0000000140150290(nSlot);
    unsigned char bLeft = GetLeft(nSlot);
    int nOwnerId = GetOwnerId(nSlot);
    if (bClear)
    {
        nSkillId = 0;
        nOwnerId = -1;
    }
    bool bResult = sub_00000001401503B0(nSkillId, bLeft, nOwnerId);
    if (bResult)
        g_0000000141ED9FF0 = bLeft ? g_0000000141ED9FF0 : nSlot;
    return bResult;
}
