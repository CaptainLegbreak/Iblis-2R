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

struct Owner_1409379D0
{
    char pad0[0x278];
    int nCount;              // 0x278
    char pad27C[0x280 - 0x27C];
    State_14093C0B0 tState;  // 0x280
    char pad281[0x314 - 0x281];
    int nIndex;              // 0x314
    Block_14093C0B0 tBlock;  // 0x318
    char pad330[0x334 - 0x330];
    bool bDirty;             // 0x334
};

// 0x00000001409379D0
void sub_00000001409379D0(Owner_1409379D0* pOwner)
{
    sub_00000001409CBB60((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
}
