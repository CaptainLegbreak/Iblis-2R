struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs the item is passed in rcx

struct Element_1405BADA0
{
    char unk0x00[0x18];
    void* pItem;                            // 0x18
};

struct Vector_1405BADA0
{
    Element_1405BADA0* pBegin;                     // 0x00
    Element_1405BADA0* pEnd;                       // 0x08
    Element_1405BADA0* pCapacity;                  // 0x10
};

inline void Free_1405BADA0(Element_1405BADA0* pStorage)
{
    if (pStorage)
        sub_00000001406DC3E0()->Free(pStorage);
}

// Releases the item of every element, frees the storage and empties the vector.
// 0x00000001405BADA0
void sub_00000001405BADA0(Vector_1405BADA0* pVector)
{
    if (pVector->pBegin)
    {
        Element_1405BADA0* pEnd = pVector->pEnd;
        for (Element_1405BADA0* pElement = pVector->pBegin; pElement != pEnd; ++pElement)
        {
            if (pElement->pItem)
                sub_000000014091C340(pElement->pItem);
        }
        Free_1405BADA0(pVector->pBegin);
        pVector->pBegin = nullptr;
        pVector->pEnd = nullptr;
        pVector->pCapacity = nullptr;
    }
}
