struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IOwned140405C70
{
    virtual void Destroy(int nFlags);
};
struct TaggedSlot140405C70
{
    unsigned long long nValue;

    // Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
    IOwned140405C70* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IOwned140405C70*)(nValue & ~1ull) : (IOwned140405C70*)this;
    }
};

// Destroys the slot's object, frees it when it was on the heap, and marks the slot empty.
// 0x0000000140405C70
void sub_0000000140405C70(TaggedSlot140405C70* pSlot)
{
    IOwned140405C70* pObject = pSlot->Get();
    if (pObject)
    {
        pObject->Destroy(0);
        if (*(unsigned char*)&pSlot->nValue & 1)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void (*pfnFree)(IAllocator_415AEB00*, void*) = pAllocator->pVtbl->Free;
            pfnFree(pAllocator, pSlot->Get());
        }
        pSlot->nValue = 1;
    }
}
