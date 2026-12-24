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

struct Owner_1408C6160
{
    char pad0[0x278];
    int nCount;              // 0x278
    char pad27C[0x280 - 0x27C];
    Array_1408C1E40 tState;  // 0x280
    char pad281[0x314 - 0x281];
    int nIndex;              // 0x314
    Block_1408CA840 tBlock;  // 0x318
    char pad330[0x334 - 0x330];
    bool bDirty;             // 0x334
};

// 0x00000001408C6160
void sub_00000001408C6160(Owner_1408C6160* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
}
