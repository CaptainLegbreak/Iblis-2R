struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
void sub_0000000140950CC0(void* pItem);   // 0x0000000140950CC0
// iblis: differs the callee takes the item in rcx; the void() declarations elsewhere leave the argument out

struct Element_14059C8C0
{
    void* pItem;                            // 0x00, released through 0x140950CC0
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
};

struct Vector_14059C8C0
{
    Element_14059C8C0* pBegin;              // 0x00
    Element_14059C8C0* pEnd;                // 0x08
    Element_14059C8C0* pCapacity;           // 0x10
};

inline void DestroyRange_14059C8C0(Element_14059C8C0* pFirst, Element_14059C8C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pItem)
            sub_0000000140950CC0(pFirst->pItem);
    }
}

// Releases a vector of 0x18-byte entries: releases each entry's item, frees the storage, and leaves the vector empty.
// 0x000000014059C8C0
void sub_000000014059C8C0(Vector_14059C8C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C8C0(pVector->pBegin, pVector->pEnd);
        Element_14059C8C0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
