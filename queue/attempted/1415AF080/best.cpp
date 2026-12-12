// The compiler's atexit destructor of a global string: frees the owned buffer.
struct IAllocator_1415AF080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415AF080* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419D50C8;   // 0x00000001419D50C8
extern void* g_00000001419D50B8;   // 0x00000001419D50B8

// 0x00000001415AF080
void sub_00000001415AF080()
{
    if (!(g_00000001419D50C8 & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419D50B8;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
