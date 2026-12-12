// Frees a global heap buffer at exit unless its capacity's top bit marks it as not owned.
struct IAllocator_00000001415AFD80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_00000001415AFD80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001419E7380;   // 0x00000001419E7380
extern long long g_00000001419E7390;   // 0x00000001419E7390

// 0x00000001415AFD80
void sub_00000001415AFD80()
{
    if (g_00000001419E7390 < 0)
        return;
    void* pData = g_00000001419E7380;
    sub_0000000140BB4BD0()->Free(pData);
}
