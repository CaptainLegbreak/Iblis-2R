// iblis: std:c++17
// Resets the owner to its defaults (the 0x140937FE0 shape, a larger owner): the base cleared, the default block
// copied in, the counters zeroed, the state reset, then both flags cleared.
struct Block_14093C0B0
{
    float aValues[6];
};

struct State_14093C0B0;
void sub_00000001409336B0(State_14093C0B0* pState);   // 0x00000001409336B0
void sub_00000001409CBB60(char* pBase);   // 0x00000001409CBB60

__declspec(align(16))
extern Block_14093C0B0 g_0000000141F96560;   // 0x0000000141F96560

struct State_14093C0B0
{
    char pad0[1];
};

struct Owner_140936470
{
    char pad0[0x278];
    int nCount;              // 0x278
    char padA[0x280 - 0x278 - 4];
    State_14093C0B0 tState;  // 0x280
    char padB[0x31C - 0x280 - 1];
    int nIndex;              // 0x31C
    Block_14093C0B0 tBlock;  // 0x320
    char padC[0x33C - 0x320 - 0x18];
    bool bDirty;             // 0x33C
    char padD[0x340 - 0x33C - 1];
    bool bFlagA;             // 0x340
    bool bFlagB;
};

// 0x0000000140936470
void sub_0000000140936470(Owner_140936470* pOwner)
{
    sub_00000001409CBB60((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlagA = false;
    pOwner->bFlagB = false;
}
