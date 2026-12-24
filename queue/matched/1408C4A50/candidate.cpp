// iblis: std:c++17
// Resets the owner to its defaults (the 0x1408C4C00 shape, a smaller owner): the base cleared, the default block
// copied in, the counters zeroed, the state reset, then the flags and the two trailing counters cleared.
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

struct Owner_1408C4A50
{
    char pad0[0x278];
    int nCount;              // 0x278
    char padA[0x280 - 0x278 - 4];
    Array_1408C1E40 tState;  // 0x280
    char padB[0x314 - 0x280 - 1];
    int nIndex;              // 0x314
    Block_1408CA840 tBlock;  // 0x318
    char padC[0x334 - 0x330];
    bool bDirty;             // 0x334
    char padD[0x338 - 0x334 - 1];
    bool bFlagA;             // 0x338
    bool bFlagB;             // 0x339
    char padE[0x33C - 0x33A];
    int nValueA;             // 0x33C
    int nValueB;             // 0x340
};

// 0x00000001408C4A50
void sub_00000001408C4A50(Owner_1408C4A50* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
    pOwner->nValueA = 0; pOwner->nValueB = 0; pOwner->bFlagA = false; pOwner->bFlagB = false;
}
