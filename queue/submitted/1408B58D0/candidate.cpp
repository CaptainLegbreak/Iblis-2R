// iblis: std:c++17
// Appends one 32-bit value to a vector, growing it by half (at least one) first when it is full; a value that lives
// in the vector itself is re-read from the new storage.
struct IAllocator_1408D6DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Vector_1408B58D0
{
    unsigned int* pData;                  // 0x00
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
            unsigned int* pNew;
            unsigned long long nBytes = nNew * sizeof(unsigned int);
            if (nBytes == 0)
                pNew = nullptr;
            else
                pNew = (unsigned int*)reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Alloc(nBytes, 4);
            unsigned int* pOut = pNew;
            unsigned int* pEnd = pData + nSize;
            for (unsigned int* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed && pData)
                reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = pNew;
            bFixed = 0;
        }
    }

    void PushBack(const unsigned int& nValue);
};

// 0x00000001408B58D0
void Vector_1408B58D0::PushBack(const unsigned int& nValue)
{
    unsigned long long nIndex = &nValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    unsigned int* pDst = pData + nSize;
    if (nIndex < nSize)
        *pDst = pData[nIndex];
    else
        *pDst = nValue;
    ++nSize;
}
