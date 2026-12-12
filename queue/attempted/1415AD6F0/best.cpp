// A global string buffer's destructor registered with atexit: frees the block unless the top bit of the
// capacity marks it as not owned.

struct sub_00000001415AD6F0_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

struct sub_00000001415AD6F0_Buffer
{
    void* pBlock;                           // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140BB4BD0
sub_00000001415AD6F0_Allocator* sub_0000000140BB4BD0();

// 0x00000001419D4388
extern sub_00000001415AD6F0_Buffer g_00000001419D4388;

// 0x00000001415AD6F0
void sub_00000001415AD6F0()
{
    if (g_00000001419D4388.nCapacity < 0)
    {
        return;
    }
    void* pBlock = g_00000001419D4388.pBlock;
    sub_0000000140BB4BD0()->Free(pBlock);
}
