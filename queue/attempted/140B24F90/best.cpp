extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Allocator_140B24F90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct ByteArray_140B24F90
{
    Allocator_140B24F90* pAllocator;   // 0x00
    unsigned char* pData;              // 0x08
    unsigned int nSize;                // 0x10
    unsigned int nCapacity;            // 0x14
};

inline void Reserve_140B24F90(ByteArray_140B24F90* pThis, unsigned int nWanted)
{
    if (nWanted <= pThis->nCapacity)
        return;
    unsigned int nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nWanted > nCapacity)
        nCapacity = nWanted;
    if (nCapacity < 8)
        nCapacity = 8;
    unsigned char* pNew = static_cast<unsigned char*>(pThis->pAllocator->Allocate(nCapacity, 1));
    unsigned long long nBytes = pThis->nSize;
    if (nBytes)
        memcpy(pNew, pThis->pData, nBytes);
    pThis->pAllocator->Free(pThis->pData);
    pThis->pData = pNew;
    pThis->nCapacity = nCapacity;
}

// Resizes the byte array: grows the storage by half (at least to the new size, at least 8) when needed and
// zero-fills the new bytes.
// 0x0000000140B24F90
void sub_0000000140B24F90(ByteArray_140B24F90* pThis, unsigned int nNewSize)
{
    if (nNewSize < pThis->nSize)
    {
        pThis->nSize = nNewSize;
        return;
    }
    Reserve_140B24F90(pThis, nNewSize);
    unsigned long long i = pThis->nSize;
    for (unsigned int n = nNewSize - pThis->nSize; n; --n, ++i)
        pThis->pData[i] = 0;
    pThis->nSize = nNewSize;
}
