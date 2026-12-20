struct GlobalAllocator_1408C1080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// A vector of ints with room for 300 of its own (bNotOwned set while it uses that buffer).
struct IntVector_1408C1080
{
    int* pData;                                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    int aBuffer[300];                           // 0x18

    IntVector_1408C1080(IntVector_1408C1080&& other);
};

// Move constructor: takes over the other vector's heap storage, or copies its ints when they sit in its own buffer
// (into a heap block when there are more than 300).
// 0x00000001408C1080
IntVector_1408C1080::IntVector_1408C1080(IntVector_1408C1080&& other)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 300;
    bNotOwned = 1;
    int* pOther = other.pData;
    if (!other.bNotOwned)
    {
        bNotOwned = 0;
        pData = pOther;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.nCapacity = 0;
        other.pData = 0;
        other.nSize = 0;
    }
    else
    {
        int* pEnd = pOther + other.nSize;
        unsigned long long nLength = pEnd - pOther;
        if (nLength > 300)
        {
            unsigned long long nBytes = nLength * sizeof(int);
            int* pNew = nBytes ? (int*)reinterpret_cast<GlobalAllocator_1408C1080*>(&g_0000000141D0CEA0)->Allocate(nBytes, 4) : 0;
            pData = pNew;
            nCapacity = nLength;
            bNotOwned = 0;
        }
        int* pDest = pData;
        for (; pOther != pEnd; ++pOther, ++pDest)
            *pDest = *pOther;
        nSize = nLength;
    }
}
