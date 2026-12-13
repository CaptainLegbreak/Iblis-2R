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

struct Owner_14093B1C0
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x418 - 9];
    int nCount;              // 0x418
    char padCount[0x420 - 0x41C];
    State_14093C0B0 tState;  // 0x420
    char padState[0x4AC - 0x421];
    int nIndex;              // 0x4AC
    Block_14093C0B0 tBlock;  // 0x4B0
    char padBlock[0x4CC - 0x4C8];
    bool bDirty;             // 0x4CC
    char padDirty[0x5B8 - 0x4CD];
    bool bFlag;              // 0x5B8
};

// Resets the object: the base part at +0x08, then the state block (as 0x14093C0B0 does), then clears the flag at
// +0x5B8.
// 0x000000014093B1C0
void sub_000000014093B1C0(Owner_14093B1C0* pOwner)
{
    sub_00000001409CBB60(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlag = false;
}
