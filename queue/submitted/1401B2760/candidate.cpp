struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Vector_1401B2760
{
    void** pBegin;      // 0x00
    void** pEnd;        // 0x08
    void** pCapacity;   // 0x10
};

// Frees every owned pointer in the vector, then its storage, and leaves it empty.
// 0x00000001401B2760
void sub_00000001401B2760(Vector_1401B2760* pVector)
{
    if (pVector->pBegin)
    {
        void** pEnd = pVector->pEnd;
        for (void** ppItem = pVector->pBegin; ppItem != pEnd; ++ppItem)
        {
            void* pItem = *ppItem;
            if (pItem)
                sub_00000001406DC3E0()->Free(pItem);
        }
        void** pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
