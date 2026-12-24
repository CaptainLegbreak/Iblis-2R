// iblis: std:c++17
// Resets the owner to its defaults (the 0x1408C6770 shape, a larger owner): the base cleared, the default block
// copied in, the counters zeroed, the state reset, then both flags cleared.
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

struct Owner_1408C4C00
{
    char pad0[0x278];
    int nCount;              // 0x278
    char padA[0x280 - 0x278 - 4];
    Array_1408C1E40 tState;  // 0x280
    char padB[0x31C - 0x280 - 1];
    int nIndex;              // 0x31C
    Block_1408CA840 tBlock;  // 0x320
    char padC[0x33C - 0x320 - 0x18];
    bool bDirty;             // 0x33C
    char padD[0x340 - 0x33C - 1];
    bool bFlagA;             // 0x340
    bool bFlagB;
};

// 0x00000001408C4C00
void sub_00000001408C4C00(Owner_1408C4C00* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
    pOwner->bFlagA = false;
    pOwner->bFlagB = false;
}
