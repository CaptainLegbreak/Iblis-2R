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

struct Owner_1409374E0
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x278 - 9];
    int nCount;              // 0x278
    char padCount[0x280 - 0x27C];
    State_14093C0B0 tState;  // 0x280
    char padState[0x30C - 0x281];
    int nIndex;              // 0x30C
    Block_14093C0B0 tBlock;  // 0x310
    char padBlock[0x32C - 0x328];
    bool bDirty;             // 0x32C
    char padDirty[0x418 - 0x32D];
    bool bFlag;              // 0x418
};

// Resets the object: the base part at +0x08, then the state block (as 0x14093C0B0 does), then clears the flag at
// +0x418.
// 0x00000001409374E0
void sub_00000001409374E0(Owner_1409374E0* pOwner)
{
    sub_00000001409CBB60(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141F96560;
    pOwner->nCount = 0;
    sub_00000001409336B0(&pOwner->tState);
    pOwner->bFlag = false;
}
