union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_14033A970
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_14033A970* pHeld = pTagged->bHeap ? (Held_14033A970*)(pTagged->nValue & ~1ull) : (Held_14033A970*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 48-byte element: a key, then a tagged slot.
struct Element_14033A970
{
    unsigned long long nKey;   // 0x00
    Tagged14005F1C0 tTagged;   // 0x08
    char aPad10[0x20];
};

// A repeated field of elements: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_14033A970
{
    Element_14033A970* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element's held object, then frees the storage and forgets it.
// 0x000000014033A970
void sub_000000014033A970(Repeated_14033A970* pRepeated)
{
    for (Element_14033A970* pElement = pRepeated->pData, *pEnd = pRepeated->pData + pRepeated->nSize; pElement != pEnd; ++pElement)
    {
        DestroyHeld(&pElement->tTagged);
    }
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pRepeated->pData = nullptr;
    }
}
