// A global string buffer's destructor registered with atexit: frees the block unless the top bit of the
// capacity marks it as not owned.

struct sub_00000001415AD7B0_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140BB4BD0
sub_00000001415AD7B0_Allocator* sub_0000000140BB4BD0();

// 0x00000001419D4410
extern void* g_00000001419D4410;
// 0x00000001419D4420
extern long long g_00000001419D4420;

// 0x00000001415AD7B0
void sub_00000001415AD7B0()
{
    if (g_00000001419D4420 < 0)
    {
        return;
    }
    void* pBlock = g_00000001419D4410;
    sub_0000000140BB4BD0()->Free(pBlock);
}
