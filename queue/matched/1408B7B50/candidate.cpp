struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// A 0x58-byte element that starts with a small vector: its buffer is on the heap while the capacity word
// is not negative.
struct Element_1408B7B50
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x58 - 0x18];
};

__forceinline void Destroy_1408B7B50(Element_1408B7B50* pElement)
{
    if (pElement->nCapacity >= 0)
    {
        void* pOld = pElement->pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
}

struct Vector_1408B7B50
{
    Element_1408B7B50* pBegin;              // 0x00
    Element_1408B7B50* pEnd;                // 0x08
    Element_1408B7B50* pCapacity;           // 0x10
};

__forceinline void DestroyRange_1408B7B50(Element_1408B7B50* pFirst, Element_1408B7B50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        Destroy_1408B7B50(pFirst);
}
__forceinline void Deallocate_1408B7B50(Element_1408B7B50* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408B7B50
void sub_00000001408B7B50(Vector_1408B7B50* pVector, Element_1408B7B50* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1408B7B50*& rFirst = pVector->pBegin;
    Element_1408B7B50*& rLast = pVector->pEnd;
    Element_1408B7B50*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408B7B50(rFirst, rLast);
        Deallocate_1408B7B50(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
