struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs the item is passed in rcx

struct Element_14054C2D0
{
    char unk0x00[0x18];
    void* pItem;                            // 0x18
};

struct Vector_14054C2D0
{
    Element_14054C2D0* pBegin;                     // 0x00
    Element_14054C2D0* pEnd;                       // 0x08
    Element_14054C2D0* pCapacity;                  // 0x10
};

inline void Free_14054C2D0(Element_14054C2D0* pStorage)
{
    if (pStorage)
        sub_000000014066C7B0()->Free(pStorage);
}

// Releases the item of every element, frees the storage and empties the vector.
// 0x000000014054C2D0
void sub_000000014054C2D0(Vector_14054C2D0* pVector)
{
    if (pVector->pBegin)
    {
        Element_14054C2D0* pEnd = pVector->pEnd;
        for (Element_14054C2D0* pElement = pVector->pBegin; pElement != pEnd; ++pElement)
        {
            if (pElement->pItem)
                Release(pElement->pItem);
        }
        Free_14054C2D0(pVector->pBegin);
        pVector->pBegin = nullptr;
        pVector->pEnd = nullptr;
        pVector->pCapacity = nullptr;
    }
}
