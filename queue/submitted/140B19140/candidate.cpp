// An allocator adapter's deallocate: hands the block to the engine allocator's Free (this is unused).

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class sub_0000000140B19140_Adapter
{
public:
    void Deallocate(void* pMemory);
};

// 0x0000000140B19140
void sub_0000000140B19140_Adapter::Deallocate(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}
