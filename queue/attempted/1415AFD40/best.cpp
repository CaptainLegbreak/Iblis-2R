// Frees a global heap buffer at exit unless its capacity's top bit marks it as not owned.
struct IAllocator_00000001415AFD40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_00000001415AFD40* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001419E7410;   // 0x00000001419E7410
extern long long g_00000001419E7420;   // 0x00000001419E7420

// 0x00000001415AFD40
void sub_00000001415AFD40()
{
    if (g_00000001419E7420 < 0)
        return;
    void* pData = g_00000001419E7410;
    sub_0000000140BB4BD0()->Free(pData);
}
