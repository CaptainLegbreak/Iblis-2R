struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
void Release(void* pItem);   // 0x00000001408DF3D0
// iblis: differs the callee takes the item in rcx; the void() declarations elsewhere leave the argument out

struct Element_14052DF90
{
    void* pItem;                            // 0x00, released through 0x1408DF3D0
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
};

struct Vector_14052DF90
{
    Element_14052DF90* pBegin;              // 0x00
    Element_14052DF90* pEnd;                // 0x08
    Element_14052DF90* pCapacity;           // 0x10
};

inline void DestroyRange_14052DF90(Element_14052DF90* pFirst, Element_14052DF90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pItem)
            Release(pFirst->pItem);
    }
}

// Releases a vector of 0x18-byte entries: releases each entry's item, frees the storage, and leaves the vector empty.
// 0x000000014052DF90
void sub_000000014052DF90(Vector_14052DF90* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DF90(pVector->pBegin, pVector->pEnd);
        Element_14052DF90* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
