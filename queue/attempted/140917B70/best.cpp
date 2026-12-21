// iblis: std:c++17
#include <new>
// Appends a zeroed pair of ints to a vector, growing it by half (at least one) first when it is full.
struct IAllocator_1408D6DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Pair_140917B70
{
    int nFirst;
    int nSecond;
};

struct Vector_140917B70
{
    Pair_140917B70* pData;                  // 0x00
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
            Pair_140917B70* pNew;
            unsigned long long nBytes = nNew * sizeof(Pair_140917B70);
            if (nBytes == 0)
                pNew = nullptr;
            else
                pNew = (Pair_140917B70*)reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Alloc(nBytes, 4);
            Pair_140917B70* pOut = pNew;
            Pair_140917B70* pEnd = pData + nSize;
            for (Pair_140917B70* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed && pData)
                reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = pNew;
            bFixed = 0;
        }
    }

    void EmplaceBack();
};

// 0x0000000140917B70
void Vector_140917B70::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Pair_140917B70* pDst = pData + nSize;
    *(unsigned long long*)pDst = 0;
    ++nSize;
}
