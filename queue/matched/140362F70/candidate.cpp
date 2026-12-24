// Runs the release at sub_000000014075F1C0, then frees a heap inline string: its data through the default allocator
// (unless the sign bit of the capacity marks it inline), then the string object itself through the allocator at
// 0x0000000141C1BEE0.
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// 0x0000000140362F70
void sub_0000000140362F70(void* pOwner, InlineString_403AEC80* pString)
{
    sub_000000014075F1C0();
    if (pString)
    {
        if (pString->nCapacity >= 0)
        {
            void* pMemory = pString->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pString->pData = nullptr;
        }
        reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pString);
    }
}
