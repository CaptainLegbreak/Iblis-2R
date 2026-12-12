struct sub_0000000140104820_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

struct sub_0000000140104820_Buffer
{
    void* pBlock;                           // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140BB4BD0
sub_0000000140104820_Allocator* sub_0000000140BB4BD0();

// 0x0000000140104820
void sub_0000000140104820(sub_0000000140104820_Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pBlock = pBuffer->pBlock;
        sub_0000000140BB4BD0()->Free(pBlock);
        pBuffer->pBlock = nullptr;
    }
}
