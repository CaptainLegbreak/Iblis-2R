struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class sub_00000001410AF3B0_Adapter
{
public:
    void Deallocate(void* pMemory);
};

// 0x00000001410AF3B0
void sub_00000001410AF3B0_Adapter::Deallocate(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}
