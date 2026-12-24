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

struct Owner_1408C6770
{
    char pad0[0x538];
    int nCount;              // 0x538
    char pad53C[0x540 - 0x53C];
    Array_1408C1E40 tState;  // 0x540
    char pad541[0x5D4 - 0x541];
    int nIndex;              // 0x5D4
    Block_1408CA840 tBlock;  // 0x5D8
    char pad5F0[0x5F4 - 0x5F0];
    bool bDirty;             // 0x5F4
};

// 0x00000001408C6770
void sub_00000001408C6770(Owner_1408C6770* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
}
