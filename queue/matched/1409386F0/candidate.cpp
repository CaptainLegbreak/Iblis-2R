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

struct Owner_1409386F0
{
    char pad0[0x418];
    int nCount;              // 0x418
    char pad41C[0x420 - 0x41C];
    State_14093C0B0 tState;  // 0x420
    char pad421[0x4B4 - 0x421];
    int nIndex;              // 0x4B4
    Block_14093C0B0 tBlock;  // 0x4B8
    char pad4D0[0x4D4 - 0x4D0];
    bool bDirty;             // 0x4D4
};

// 0x00000001409386F0
void sub_00000001409386F0(Owner_1409386F0* pOwner)
{
    sub_00000001409CBB60((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
}
