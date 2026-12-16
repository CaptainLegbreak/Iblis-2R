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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_1407BBD10
{
    virtual void Destroy(int nFlags);
};

struct Entry_1407BBD10
{
    unsigned long long nTagged;             // 0x00
    unsigned char aUnknown08[0x48 - 0x08];
};

struct Array_1407BBD10
{
    Entry_1407BBD10* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every entry's tagged object (bit 0 set: a heap pointer with the tag cleared, otherwise the object lives in
// the entry), then frees the buffer through the allocator unless the capacity is negative (borrowed storage).
// 0x00000001407BBD10
void sub_00000001407BBD10(Array_1407BBD10* pArray)
{
    Entry_1407BBD10* pEntry = pArray->pData;
    Entry_1407BBD10* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        Object_1407BBD10* pObject;
        if (*(unsigned char*)pEntry & 1)
            pObject = (Object_1407BBD10*)(pEntry->nTagged & ~1ull);
        else
            pObject = (Object_1407BBD10*)pEntry;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)pEntry);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        Entry_1407BBD10* pData = pArray->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pVtbl->Free(pAllocator, pData);
        pArray->pData = nullptr;
    }
}
