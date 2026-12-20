// iblis: std:c++17
// Appends one 8-bit value to a vector, growing it by half (at least one) first when it is full; a value that lives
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

struct Vector_1408B6C10
{
    unsigned char* pData;                  // 0x00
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
            unsigned char* pNew;
            if (nNew == 0)
                pNew = nullptr;
            else
                pNew = (unsigned char*)reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Alloc(nNew, 1);
            unsigned char* pOut = pNew;
            unsigned char* pEnd = pData + nSize;
            for (unsigned char* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed && pData)
                reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = pNew;
            bFixed = 0;
        }
    }

    void PushBack(const unsigned char& nValue);
};

// 0x00000001408B6C10
void Vector_1408B6C10::PushBack(const unsigned char& nValue)
{
    unsigned long long nIndex = &nValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    unsigned char* pDst = pData + nSize;
    if (nIndex < nSize)
        *pDst = pData[nIndex];
    else
        *pDst = nValue;
    ++nSize;
}
