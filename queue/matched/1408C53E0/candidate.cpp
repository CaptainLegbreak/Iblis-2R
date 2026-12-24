// iblis: std:c++17
// Resets the owner to its defaults (the 0x1408C4C00 shape, a larger owner): the base cleared, the default block
// copied in, the counters zeroed, the state reset, then both flags and two counters cleared.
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

struct Owner_1408C53E0
{
    char pad0[0x538];
    int nCount;              // 0x538
    char padA[0x540 - 0x538 - 4];
    Array_1408C1E40 tState;  // 0x540
    char padB[0x5D4 - 0x540 - 1];
    int nIndex;              // 0x5D4
    Block_1408CA840 tBlock;  // 0x5D8
    char padC[0x5F4 - 0x5D8 - 0x18];
    bool bDirty;             // 0x5F4
    char padD[0x5F8 - 0x5F4 - 1];
    bool bFlagA;             // 0x5F8
    bool bFlagB;
    char padE[2];
    int nPending;            // 0x5FC
    int nDone;               // 0x600
};

// 0x00000001408C53E0
void sub_00000001408C53E0(Owner_1408C53E0* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
    pOwner->nPending = 0;
    pOwner->nDone = 0;
    pOwner->bFlagA = false;
    pOwner->bFlagB = false;
}
