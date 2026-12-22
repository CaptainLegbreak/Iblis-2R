// Resets the owner to its default block, clears its counters and state, and drops the pending flag.
struct Block_14093C0B0
{
    float aValues[6];
};

struct State_14093C0B0;
void sub_00000001409336B0(State_14093C0B0* pState);   // 0x00000001409336B0

__declspec(align(16))
extern Block_14093C0B0 g_0000000141F96560;   // 0x0000000141F96560

struct State_14093C0B0
{
    char pad0[1];
};

struct Owner_0000000140936B40
{
    char pad0[0x368];
    int nCount;              // 0x368
    char pad36C[0x370 - 0x36C];
    State_14093C0B0 tState;  // 0x370
    char pad371[0x3EC - 0x371];
    int nIndex;              // 0x3EC
    Block_14093C0B0 tBlock;  // 0x3F0
    char pad408[0x40C - 0x408];
    bool bDirty;             // 0x40C
    char pad40D[0x410 - 0x40D];
    bool bPending;           // 0x410
};

// 0x0000000140936B40
void sub_0000000140936B40(Owner_0000000140936B40* pOwner)
{
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bPending = false;
}
