struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_00000001415D70A0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

void sub_00000001400DB630(void* pObject);   // 0x00000001400DB630
// iblis: differs takes the object in rcx here; the other unit declares it with no parameters
extern char g_0000000142620AE8[];   // 0x0000000142620AE8
extern Buffer_00000001415D70A0 g_000000014261E1D0;   // 0x000000014261E1D0

// At-exit destructor of a global: one member's destructor, then its buffer.
// 0x00000001415D70A0
void sub_00000001415D70A0()
{
    sub_00000001400DB630(g_0000000142620AE8);
    if (g_000000014261E1D0.nCapacity >= 0)
    {
        void* pMemory = g_000000014261E1D0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_000000014261E1D0.pData = nullptr;
    }
}
