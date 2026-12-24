struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14052DD50
{
    char a[0x20];
};
void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs only the object pointer is passed on this path, as most matched callers declare it
struct Vector_14052DD50
{
    Element_14052DD50* pBegin;   // 0x00
    Element_14052DD50* pEnd;   // 0x08
    Element_14052DD50* pCapacity;   // 0x10
};
inline void DestroyRange_14052DD50(Element_14052DD50* pFirst, Element_14052DD50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        Member_14006EFD0(reinterpret_cast<char*>(pFirst));
}

// Releases a vector of 0x20-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014052DD50
void sub_000000014052DD50(Vector_14052DD50* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DD50(pVector->pBegin, pVector->pEnd);
        Element_14052DD50* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
