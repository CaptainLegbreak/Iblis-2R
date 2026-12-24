struct Block_1408CA840
{
    float aValues[6];
};

struct Array_1408C1E40;
void sub_0000000140958F50(char* pBase);   // 0x0000000140958F50

__declspec(align(16))
extern Block_1408CA840 g_0000000141EA7150;   // 0x0000000141EA7150

struct Array_1408C1E40
{
    void Clear();   // 0x00000001408C1E40
    char pad0[1];
};

struct Owner_1408C8900
{
    char pad0[8];
    char tBase[1];           // 0x08
    char pad9[0x538 - 9];
    int nCount;              // 0x538
    char padCount[0x540 - 0x53C];
    Array_1408C1E40 tState;  // 0x540
    char padState[0x5CC - 0x541];
    int nIndex;              // 0x5CC
    Block_1408CA840 tBlock;  // 0x5D0
    char padBlock[0x5EC - 0x5E8];
    bool bDirty;             // 0x5EC
    char padDirty[0x6D8 - 0x5ED];
    bool bFlag;              // 0x6D8
};

// Resets the object: the base part at +0x08, then the state block (as 0x1408CA840 does), then clears the flag at
// +0x6D8.
// 0x00000001408C8900
void sub_00000001408C8900(Owner_1408C8900* pOwner)
{
    sub_0000000140958F50(pOwner->tBase);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
    pOwner->bFlag = false;
}
