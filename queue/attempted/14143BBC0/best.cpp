// Frees a tagged block: bit 0 set means the word holds a heap pointer, otherwise the block is the word itself; then resets the word to the empty tag.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Tagged_14143BBC0
{
    union
    {
        unsigned long long nValue;
        unsigned char bTag;
    };
};

// 0x000000014143BBC0
void sub_000000014143BBC0(Tagged_14143BBC0* pThis)
{
    if (pThis->bTag & 1)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        if (pThis->bTag & 1)
        {
            pAllocator->Free((void*)(pThis->nValue & ~1ULL));
            pThis->nValue = 1;
            return;
        }
        pAllocator->Free(pThis);
    }
    pThis->nValue = 1;
}
