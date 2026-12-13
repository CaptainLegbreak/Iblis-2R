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

struct Owner_14093A170
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x538 - 9];
    int nCount;              // 0x538
    char padCount[0x540 - 0x53C];
    State_14093C0B0 tState;  // 0x540
    char padState[0x5CC - 0x541];
    int nIndex;              // 0x5CC
    Block_14093C0B0 tBlock;  // 0x5D0
    char padBlock[0x5EC - 0x5E8];
    bool bDirty;             // 0x5EC
    char padDirty[0x6D8 - 0x5ED];
    bool bFlag;              // 0x6D8
};

// Resets the object: the base part at +0x08, then the state block (as 0x14093C0B0 does), then clears the flag at
// +0x6D8.
// 0x000000014093A170
void sub_000000014093A170(Owner_14093A170* pOwner)
{
    sub_00000001409CBB60(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlag = false;
}
