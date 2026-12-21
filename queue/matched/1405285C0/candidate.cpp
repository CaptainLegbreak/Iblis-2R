// iblis: std:c++17
// Appends one 16-bit value to a vector, growing it by half (at least one) first when it is full; a value that lives
// in the vector itself is re-read from the new storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_1405285C0
{
    unsigned short* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount)
    {
        if (nCount > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nCount)
                nNew = nCount;
            nCapacity = nNew;
            unsigned short* pNew = (unsigned short*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(unsigned short), 0x10);
            unsigned short* pOut = pNew;
            unsigned short* pEnd = pData + nSize;
            for (unsigned short* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bFixed = 0;
        }
    }

    void PushBack(const unsigned short& nValue);
};

// 0x00000001405285C0
void Vector_1405285C0::PushBack(const unsigned short& nValue)
{
    unsigned long long nIndex = &nValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    unsigned short* pDst = pData + nSize;
    if (nIndex < nSize)
        *pDst = pData[nIndex];
    else
        *pDst = nValue;
    ++nSize;
}
