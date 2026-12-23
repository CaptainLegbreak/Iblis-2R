struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14057DF90
{
    ~Element_14057DF90();   // 0x000000014057DF90
    char a[0xd0];
};
struct Vector_14059DEF0
{
    Element_14057DF90* pBegin;   // 0x00
    Element_14057DF90* pEnd;   // 0x08
    Element_14057DF90* pCapacity;   // 0x10
};
inline void DestroyRange_14059DEF0(Element_14057DF90* pFirst, Element_14057DF90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14057DF90();
}

// Releases a vector of 0xd0-byte elements: destroys each one, frees the storage through the allocator and leaves
// the vector empty.
// 0x000000014059DEF0
void sub_000000014059DEF0(Vector_14059DEF0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059DEF0(pVector->pBegin, pVector->pEnd);
        Element_14057DF90* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
