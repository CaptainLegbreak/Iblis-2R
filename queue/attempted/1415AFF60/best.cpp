// A global string buffer's destructor registered with atexit: frees the block unless the top bit of the
// capacity marks it as not owned.

struct sub_00000001415AFF60_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

struct sub_00000001415AFF60_Buffer
{
    void* pBlock;                           // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140BB4BD0
sub_00000001415AFF60_Allocator* sub_0000000140BB4BD0();

// 0x00000001419E75C0
extern sub_00000001415AFF60_Buffer g_00000001419E75C0;

// 0x00000001415AFF60
void sub_00000001415AFF60()
{
    if (g_00000001419E75C0.nCapacity < 0)
    {
        return;
    }
    void* pBlock = g_00000001419E75C0.pBlock;
    sub_0000000140BB4BD0()->Free(pBlock);
}
