// Runs the release at sub_00000001407D0100, then frees a heap inline string: its data through the default allocator
// (unless the sign bit of the capacity marks it inline), then the string object itself through the allocator at
// 0x0000000141D0B100.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct InlineString_403AEC80
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

// 0x00000001403AEC80
void sub_00000001403AEC80(void* pOwner, InlineString_403AEC80* pString)
{
    sub_00000001407D0100();
    if (pString)
    {
        if (pString->nCapacity >= 0)
        {
            void* pMemory = pString->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pString->pData = nullptr;
        }
        reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pString);
    }
}
