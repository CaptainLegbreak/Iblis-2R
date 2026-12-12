struct sub_000000014097C090_Block
{
    unsigned long long aData[16];
};

struct sub_000000014097C090_Object
{
    char pad0x00[0x10];
    sub_000000014097C090_Block tBlock;      // 0x10
};

// 0x000000014097C090
void sub_000000014097C090(const sub_000000014097C090_Object* pThis, sub_000000014097C090_Block** ppOut)
{
    **ppOut = pThis->tBlock;
}
