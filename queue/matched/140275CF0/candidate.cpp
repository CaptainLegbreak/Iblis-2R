struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 0x78-byte element, copied bitwise.
struct Element_140275CF0
{
    unsigned long long aWords[15];
};

// A repeated field of elements: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_140275CF0
{
    Element_140275CF0* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Copies every element out to pDest, then frees the storage and forgets it.
// 0x0000000140275CF0
void sub_0000000140275CF0(Repeated_140275CF0* pRepeated, Element_140275CF0* pDest)
{
    for (Element_140275CF0* pElement = pRepeated->pData, *pEnd = pRepeated->pData + pRepeated->nSize; pElement != pEnd; ++pElement)
    {
        *pDest++ = *pElement;
    }
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140B3AC60()->Free(pData);
        pRepeated->pData = nullptr;
    }
}
