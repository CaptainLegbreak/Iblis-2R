// A memory resource's allocate: forwards the size and alignment to the global allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x0000000140B190D0
void* sub_0000000140B190D0(void* pThis, unsigned long long nSize, unsigned long long nAlignment)
{
    return sub_0000000140BB4BD0()->Allocate(nSize, nAlignment);
}
