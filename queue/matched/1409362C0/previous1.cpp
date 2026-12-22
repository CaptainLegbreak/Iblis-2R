// iblis: std:c++17
// Resets the owner to its defaults (the 0x140936470 shape, a smaller owner): the base cleared, the default block
// copied in, the counters zeroed, the state reset, then the flags and the two trailing counters cleared.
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

struct Owner_1409362C0
{
    char pad0[0x278];
    int nCount;              // 0x278
    char padA[0x280 - 0x278 - 4];
    State_14093C0B0 tState;  // 0x280
    char padB[0x314 - 0x280 - 1];
    int nIndex;              // 0x314
    Block_14093C0B0 tBlock;  // 0x318
    char padC[0x334 - 0x330];
    bool bDirty;             // 0x334
    char padD[0x338 - 0x334 - 1];
    bool bFlagA;             // 0x338
    bool bFlagB;             // 0x339
    char padE[0x33C - 0x33A];
    int nValueA;             // 0x33C
    int nValueB;             // 0x340
};

// 0x00000001409362C0
void sub_00000001409362C0(Owner_1409362C0* pOwner)
{
    sub_00000001409CBB60((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->nValueA = 0; pOwner->nValueB = 0; pOwner->bFlagA = false; pOwner->bFlagB = false;
}
