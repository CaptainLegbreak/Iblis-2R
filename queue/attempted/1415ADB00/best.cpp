// A global string buffer's destructor registered with atexit: frees the block unless the top bit of the
// capacity marks it as not owned.

struct sub_00000001415ADB00_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

// 0x0000000140BB4BD0
sub_00000001415ADB00_Allocator* sub_0000000140BB4BD0();

// 0x00000001419D4628
extern void* g_00000001419D4628;
// 0x00000001419D4638
extern long long g_00000001419D4638;

// 0x00000001415ADB00
void sub_00000001415ADB00()
{
    if (g_00000001419D4638 < 0)
    {
        return;
    }
    void* pBlock = g_00000001419D4628;
    sub_0000000140BB4BD0()->Free(pBlock);
}
