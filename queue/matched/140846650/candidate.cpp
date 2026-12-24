struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

// A 0x58-byte element that starts with a small vector: its buffer is on the heap while the capacity word
// is not negative.
struct Element_140846650
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x58 - 0x18];
};

__forceinline void Destroy_140846650(Element_140846650* pElement)
{
    if (pElement->nCapacity >= 0)
    {
        void* pOld = pElement->pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
}

struct Vector_140846650
{
    Element_140846650* pBegin;              // 0x00
    Element_140846650* pEnd;                // 0x08
    Element_140846650* pCapacity;           // 0x10
};

__forceinline void DestroyRange_140846650(Element_140846650* pFirst, Element_140846650* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        Destroy_140846650(pFirst);
}
__forceinline void Deallocate_140846650(Element_140846650* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140846650
void sub_0000000140846650(Vector_140846650* pVector, Element_140846650* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140846650*& rFirst = pVector->pBegin;
    Element_140846650*& rLast = pVector->pEnd;
    Element_140846650*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140846650(rFirst, rLast);
        Deallocate_140846650(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
