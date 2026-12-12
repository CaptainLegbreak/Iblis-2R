struct sub_00000001415D7E10_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

extern void* g_00000001426215A0;   // 0x00000001426215A0
extern long long g_00000001426215B0;   // 0x00000001426215B0
sub_00000001415D7E10_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x00000001415D7E10
void sub_00000001415D7E10()
{
    if (g_00000001426215B0 >= 0)
    {
        void* pMemory = g_00000001426215A0;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
