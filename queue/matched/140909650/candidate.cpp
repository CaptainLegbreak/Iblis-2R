struct sub_0000000140909650_Block
{
    unsigned long long aData[16];
};

struct sub_0000000140909650_Object
{
    char pad0x00[0x10];
    sub_0000000140909650_Block tBlock;      // 0x10
};

// 0x0000000140909650
void sub_0000000140909650(const sub_0000000140909650_Object* pThis, sub_0000000140909650_Block** ppOut)
{
    **ppOut = pThis->tBlock;
}
