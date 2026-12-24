// iblis: std:c++17
// Appends one pair of 32-bit values to a vector, growing it by half (at least one) first when it is full; a value that lives
// in the vector itself is re-read from the new storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pair_140210040
{
    int nA;
    int nB;

    Pair_140210040& operator=(const Pair_140210040& other)
    {
        nA = other.nA;
        nB = other.nB;
        return *this;
    }
};

struct Vector_140210040
{
    Pair_140210040* pData;                  // 0x00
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
            Pair_140210040* pNew = (Pair_140210040*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Pair_140210040), 16);
            Pair_140210040* pOut = pNew;
            Pair_140210040* pEnd = pData + nSize;
            for (Pair_140210040* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bFixed = 0;
        }
    }

    void PushBack(const Pair_140210040& nValue);
};

// 0x0000000140210040
void Vector_140210040::PushBack(const Pair_140210040& nValue)
{
    unsigned long long nIndex = &nValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Pair_140210040* pDst = pData + nSize;
    if (nIndex < nSize)
        *pDst = pData[nIndex];
    else
        *pDst = nValue;
    ++nSize;
}
