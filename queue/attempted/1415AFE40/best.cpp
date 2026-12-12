// Frees a global heap buffer at exit unless its capacity's top bit marks it as not owned.
struct IAllocator_00000001415AFE40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_00000001415AFE40* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001419E73E0;   // 0x00000001419E73E0
extern long long g_00000001419E73F0;   // 0x00000001419E73F0

// 0x00000001415AFE40
void sub_00000001415AFE40()
{
    if (g_00000001419E73F0 < 0)
        return;
    void* pData = g_00000001419E73E0;
    sub_0000000140BB4BD0()->Free(pData);
}
