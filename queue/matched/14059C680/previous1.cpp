struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14059C680
{
    char a[0x20];
};
void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs only the object pointer is passed on this path, as most matched callers declare it
struct Vector_14059C680
{
    Element_14059C680* pBegin;   // 0x00
    Element_14059C680* pEnd;   // 0x08
    Element_14059C680* pCapacity;   // 0x10
};
inline void DestroyRange_14059C680(Element_14059C680* pFirst, Element_14059C680* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140085E30(reinterpret_cast<char*>(pFirst));
}

// Releases a vector of 0x20-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014059C680
void sub_000000014059C680(Vector_14059C680* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C680(pVector->pBegin, pVector->pEnd);
        Element_14059C680* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
