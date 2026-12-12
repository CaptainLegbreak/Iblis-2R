// A global string buffer's destructor registered with atexit: frees the block unless the top bit of the
// capacity marks it as not owned.

struct sub_00000001415AD670_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140BB4BD0
sub_00000001415AD670_Allocator* sub_0000000140BB4BD0();

// 0x00000001419D4478
extern void* g_00000001419D4478;
// 0x00000001419D4488
extern long long g_00000001419D4488;

// 0x00000001415AD670
void sub_00000001415AD670()
{
    if (g_00000001419D4488 < 0)
    {
        return;
    }
    void* pBlock = g_00000001419D4478;
    sub_0000000140BB4BD0()->Free(pBlock);
}
