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

struct Owner_14093AA70
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x2A0 - 9];
    int nCount;              // 0x2A0
    char padCount[0x2A8 - 0x2A4];
    State_14093C0B0 tState;  // 0x2A8
    char padState[0x334 - 0x2A9];
    int nIndex;              // 0x334
    Block_14093C0B0 tBlock;  // 0x338
    char padBlock[0x354 - 0x350];
    bool bDirty;             // 0x354
    char padDirty[0x440 - 0x355];
    bool bFlag;              // 0x440
};

// Resets the object: the base part at +0x08, then the state block (as 0x14093C0B0 does), then clears the flag at
// +0x440.
// 0x000000014093AA70
void sub_000000014093AA70(Owner_14093AA70* pOwner)
{
    sub_00000001409CBB60(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlag = false;
}
