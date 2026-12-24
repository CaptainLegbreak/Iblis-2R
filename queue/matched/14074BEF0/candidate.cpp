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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Object_14074BEF0
{
    virtual void Destroy(int nFlags);
};

struct Entry_14074BEF0
{
    unsigned long long nTagged;             // 0x00
    unsigned char aUnknown08[0x48 - 0x08];
};

struct Array_14074BEF0
{
    Entry_14074BEF0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every entry's tagged object (bit 0 set: a heap pointer with the tag cleared, otherwise the object lives in
// the entry), then frees the buffer through the allocator unless the capacity is negative (borrowed storage).
// 0x000000014074BEF0
void sub_000000014074BEF0(Array_14074BEF0* pArray)
{
    Entry_14074BEF0* pEntry = pArray->pData;
    Entry_14074BEF0* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        Object_14074BEF0* pObject;
        if (*(unsigned char*)pEntry & 1)
            pObject = (Object_14074BEF0*)(pEntry->nTagged & ~1ull);
        else
            pObject = (Object_14074BEF0*)pEntry;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)pEntry);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        Entry_14074BEF0* pData = pArray->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        pAllocator->pVtbl->Free(pAllocator, pData);
        pArray->pData = nullptr;
    }
}
