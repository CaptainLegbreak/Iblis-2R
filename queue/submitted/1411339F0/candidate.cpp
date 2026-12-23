struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class sub_00000001411339F0_Adapter
{
public:
    void Deallocate(void* pMemory);
};

// 0x00000001411339F0
void sub_00000001411339F0_Adapter::Deallocate(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}
