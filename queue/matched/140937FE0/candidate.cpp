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

struct Owner_140937FE0
{
    char pad0[0x538];
    int nCount;              // 0x538
    char pad53C[0x540 - 0x53C];
    State_14093C0B0 tState;  // 0x540
    char pad541[0x5D4 - 0x541];
    int nIndex;              // 0x5D4
    Block_14093C0B0 tBlock;  // 0x5D8
    char pad5F0[0x5F4 - 0x5F0];
    bool bDirty;             // 0x5F4
};

// 0x0000000140937FE0
void sub_0000000140937FE0(Owner_140937FE0* pOwner)
{
    sub_00000001409CBB60((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
}
