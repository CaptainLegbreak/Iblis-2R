// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IntVector_140C472C0
{
    int* pData;                                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            int* pNew = (int*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(int), 0x10);
            int* pDest = pNew;
            for (int* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                *pDest = *p;
            if (!bNotOwned)
            {
                int* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const int* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x0000000140C472C0
void IntVector_140C472C0::PushBack(const int* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    int* pSlot = pData + nSize;
    if (nIndex < nSize)
        *pSlot = pData[nIndex];
    else
        *pSlot = *pValue;
    ++nSize;
}
