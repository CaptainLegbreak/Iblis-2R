// Frees a tagged buffer (low bit set means it is on the heap) and resets it to the empty tag.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Tagged_0000000140A491E0
{
    unsigned long long nValue;

    bool IsHeap() const { return (*(const unsigned char*)this & 1) != 0; }
};

// 0x0000000140A491E0
void sub_0000000140A491E0(Tagged_0000000140A491E0* pThis)
{
    if (pThis->IsHeap())
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        if (pThis->IsHeap())
        {
            pAllocator->Free((void*)(pThis->nValue & ~1ull));
        }
        else
        {
            pAllocator->Free(pThis);
        }
    }
    pThis->nValue = 1;
}
