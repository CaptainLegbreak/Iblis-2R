// The compiler's atexit destructor of a global string: frees the owned buffer.
struct IAllocator_1415AF340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415AF340* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419D5458;   // 0x00000001419D5458
extern void* g_00000001419D5448;   // 0x00000001419D5448

// 0x00000001415AF340
void sub_00000001415AF340()
{
    if (!(g_00000001419D5458 & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419D5448;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
