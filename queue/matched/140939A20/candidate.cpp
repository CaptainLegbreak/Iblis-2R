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

struct Owner_140939A20
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x520 - 9];
    int nCount;              // 0x520
    char padCount[0x528 - 0x524];
    State_14093C0B0 tState;  // 0x528
    char padState[0x5B4 - 0x529];
    int nIndex;              // 0x5B4
    Block_14093C0B0 tBlock;  // 0x5B8
    char padBlock[0x5D4 - 0x5D0];
    bool bDirty;             // 0x5D4
    char padDirty[0x6C0 - 0x5D5];
    bool bFlag;              // 0x6C0
};

// Resets the object: the base part at +0x08, then the state block (as 0x14093C0B0 does), then clears the flag at
// +0x6C0.
// 0x0000000140939A20
void sub_0000000140939A20(Owner_140939A20* pOwner)
{
    sub_00000001409CBB60(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlag = false;
}
