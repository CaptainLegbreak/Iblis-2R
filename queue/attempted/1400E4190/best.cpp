extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_1400E4190
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct ByteArray_1400E4190
{
    IAllocator_1400E4190* pAllocator;       // 0x00
    unsigned char* pData;                   // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline unsigned int Max_1400E4190(unsigned int a, unsigned int b) { return a < b ? b : a; }

// Grows the byte array's storage to hold at least nCapacity bytes (by half again, at least 8).
// 0x00000001400E4190
void sub_00000001400E4190(ByteArray_1400E4190* pArray, unsigned int nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    unsigned int nGrow = pArray->nCapacity + (pArray->nCapacity >> 1);
    unsigned int nNewCapacity = Max_1400E4190(Max_1400E4190(nCapacity, nGrow), 8u);
    unsigned char* pData = (unsigned char*)pArray->pAllocator->Allocate(nNewCapacity, 1);
    unsigned long long nBytes = pArray->nSize;
    if (nBytes)
        memcpy(pData, pArray->pData, nBytes);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = nNewCapacity;
}
