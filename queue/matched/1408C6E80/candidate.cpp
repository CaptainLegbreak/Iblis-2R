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

struct Owner_1408C6E80
{
    char pad0[0x418];
    int nCount;              // 0x418
    char pad41C[0x420 - 0x41C];
    Array_1408C1E40 tState;  // 0x420
    char pad421[0x4B4 - 0x421];
    int nIndex;              // 0x4B4
    Block_1408CA840 tBlock;  // 0x4B8
    char pad4D0[0x4D4 - 0x4D0];
    bool bDirty;             // 0x4D4
};

// 0x00000001408C6E80
void sub_00000001408C6E80(Owner_1408C6E80* pOwner)
{
    sub_0000000140958F50((char*)pOwner + 8);
    pOwner->bDirty = true;
    pOwner->nIndex = 0;
    pOwner->tBlock = g_0000000141EA7150;
    pOwner->nCount = 0;
    (&pOwner->tState)->Clear();
}
