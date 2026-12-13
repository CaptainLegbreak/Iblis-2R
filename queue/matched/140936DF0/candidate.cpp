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

struct Owner_140936DF0
{
    char pad0[0x538];
    int nCount;              // 0x538
    char padA[0x540 - 0x538 - 4];
    State_14093C0B0 tState;  // 0x540
    char padB[0x5DC - 0x540 - 1];
    int nIndex;              // 0x5DC
    Block_14093C0B0 tBlock;  // 0x5E0
    char padC[0x5FC - 0x5E0 - 0x18];
    bool bDirty;             // 0x5FC
    char padD[0x600 - 0x5FC - 1];
    bool bFlagA;             // 0x600
    bool bFlagB;
};

// 0x0000000140936DF0
void sub_0000000140936DF0(Owner_140936DF0* pOwner)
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
