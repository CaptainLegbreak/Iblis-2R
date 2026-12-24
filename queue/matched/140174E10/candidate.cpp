struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vector_140174E10
{
    void** pBegin;      // 0x00
    void** pEnd;        // 0x08
    void** pCapacity;   // 0x10
};

// Frees every owned pointer in the vector, then its storage, and leaves it empty.
// 0x0000000140174E10
void sub_0000000140174E10(Vector_140174E10* pVector)
{
    if (pVector->pBegin)
    {
        void** pEnd = pVector->pEnd;
        for (void** ppItem = pVector->pBegin; ppItem != pEnd; ++ppItem)
        {
            void* pItem = *ppItem;
            if (pItem)
                sub_000000014066C7B0()->Free(pItem);
        }
        void** pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
