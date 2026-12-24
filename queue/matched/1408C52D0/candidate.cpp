// Resets the owner to its default block, clears its counters and state, and drops the pending flag.
struct Block_1408CA840
{
    float aValues[6];
};

struct Array_1408C1E40;

__declspec(align(16))
extern Block_1408CA840 g_0000000141EA7150;   // 0x0000000141EA7150

struct Array_1408C1E40
{
    void Clear();   // 0x00000001408C1E40
    char pad0[1];
};

struct Owner_00000001408C52D0
{
    char pad0[0x368];
    int nCount;              // 0x368
    char pad36C[0x370 - 0x36C];
    Array_1408C1E40 tState;  // 0x370
    char pad371[0x3EC - 0x371];
    int nIndex;              // 0x3EC
    Block_1408CA840 tBlock;  // 0x3F0
    char pad408[0x40C - 0x408];
    bool bDirty;             // 0x40C
    char pad40D[0x410 - 0x40D];
    bool bPending;           // 0x410
};

// 0x00000001408C52D0
void sub_00000001408C52D0(Owner_00000001408C52D0* pOwner)
{
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
    pOwner->bPending = false;
}
