union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_1402EFD20
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_1402EFD20* pHeld = pTagged->bHeap ? (Held_1402EFD20*)(pTagged->nValue & ~1ull) : (Held_1402EFD20*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 48-byte element: a key, then a tagged slot.
struct Element_1402EFD20
{
    unsigned long long nKey;   // 0x00
    Tagged14005F1C0 tTagged;   // 0x08
    char aPad10[0x20];
};

// A repeated field of elements: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_1402EFD20
{
    Element_1402EFD20* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element's held object, then frees the storage and forgets it.
// 0x00000001402EFD20
void sub_00000001402EFD20(Repeated_1402EFD20* pRepeated)
{
    for (Element_1402EFD20* pElement = pRepeated->pData, *pEnd = pRepeated->pData + pRepeated->nSize; pElement != pEnd; ++pElement)
    {
        DestroyHeld(&pElement->tTagged);
    }
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140B3AC60()->Free(pData);
        pRepeated->pData = nullptr;
    }
}
