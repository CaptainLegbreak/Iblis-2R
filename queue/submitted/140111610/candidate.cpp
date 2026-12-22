// iblis: std:c++17
// Appends a pointer to a vector of pointers (capacity's top bit: storage not owned), growing it by half when full.
// The value may be one of the vector's own elements: its index is taken before growing, and it is read from the
// new storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PointerArray_0000000140111700;
void sub_0000000140111700(PointerArray_0000000140111700* pArray, void** pDest);   // 0x0000000140111700

struct PointerVector_140111610
{
    void** pData;                               // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNext = nCapacity + (nCapacity >> 1);
            if (nNext < nRequired)
                nNext = nRequired;
            nCapacity = nNext;
            void** pFresh = (void**)sub_0000000140BB4BD0()->Allocate(nNext * sizeof(void*), 16);
            sub_0000000140111700((PointerArray_0000000140111700*)this, pFresh);
            bNotOwned = 0;
            pData = pFresh;
        }
    }

};

// 0x0000000140111610
void sub_0000000140111610(PointerVector_140111610* pVector, void* const* pValue)
{
    unsigned long long nIndex = pValue - pVector->pData;
    if (pVector->nSize == pVector->nCapacity)
        pVector->Reserve(pVector->nCapacity + 1);
    void** pSlot = &pVector->pData[pVector->nSize];
    if (nIndex < pVector->nSize)
    {
        *pSlot = pVector->pData[nIndex];
    }
    else
    {
        *pSlot = *pValue;
    }
    ++pVector->nSize;
}
