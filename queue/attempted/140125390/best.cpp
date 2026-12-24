struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DEAD50;   // 0x0000000141DEAD50
int sub_0000000140122F80();   // 0x0000000140122F80
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
int sub_0000000140125140(int nSlot);   // 0x0000000140125140
bool sub_0000000140125260(int nId, bool bFirst, int nOwnerId);   // 0x0000000140125260

// A skill slot: the skill id, the owner and which hand it goes to.
struct Slot_140125390
{
    int nSkillId;                           // 0x00
    int nOwnerId;                           // 0x04
    bool bLeft;                             // 0x08
};

static __forceinline const Object_140122F50& GetEntry(int nSlot)
{
    return g_0000000141DCF25F ? g_0000000141D23270[sub_0000000140122F80() + nSlot] : g_0000000141D230B0[nSlot];
}
static __forceinline int GetSkillId(int nSlot) { return *(const int*)(GetEntry(nSlot).aData + 0); }
static __forceinline int GetOwnerId(int nSlot) { return *(const int*)(GetEntry(nSlot).aData + 4); }
static __forceinline unsigned char GetLeft(int nSlot) { return *(const unsigned char*)(GetEntry(nSlot).aData + 8); }

static __forceinline const Slot_140125390* GetSlot(int nSlot)
{
    const Object_140122F50* pEntry = g_0000000141DCF25F ? &g_0000000141D23270[sub_0000000140122F80() + nSlot] : &g_0000000141D230B0[nSlot];
    return (const Slot_140125390*)pEntry->aData;
}

// Puts the skill of a slot on a hand (or clears it), unless the slot is empty or one of two panels is open; remembers
// the slot for the right hand.
// 0x0000000140125390
bool sub_0000000140125390(int nSlot, bool bClear)
{
    if (GetSkillId(nSlot) == -1)
        return false;
    if (sub_00000001400A03E0(9) || sub_00000001400A03E0(0x1F))
        return false;
    int nSkillId = sub_0000000140125140(nSlot);
    unsigned char bLeft = GetLeft(nSlot);
    int nOwnerId = GetOwnerId(nSlot);
    if (bClear)
    {
        nSkillId = 0;
        nOwnerId = -1;
    }
    bool bResult = sub_0000000140125260(nSkillId, bLeft, nOwnerId);
    if (bResult)
        g_0000000141DEAD50 = bLeft ? g_0000000141DEAD50 : nSlot;
    return bResult;
}
