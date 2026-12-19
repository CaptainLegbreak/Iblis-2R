extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct IAllocator_1400E40E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct ByteArray_1400E40E0
{
    IAllocator_1400E40E0* pAllocator;       // 0x00
    unsigned char* pData;                   // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

// Shrinks the buffer to its size (at least 8 bytes), or frees it when empty.
// 0x00000001400E40E0
void sub_00000001400E40E0(ByteArray_1400E40E0* pArray)
{
    unsigned int nNew = pArray->nSize;
    if (nNew == 0)
    {
        pArray->pAllocator->Free(pArray->pData);
        pArray->pData = nullptr;
        pArray->nCapacity = 0;
        return;
    }
    if (nNew < 8)
        nNew = 8;
    if (nNew < pArray->nCapacity)
    {
        unsigned char* pNew = (unsigned char*)pArray->pAllocator->Alloc(nNew, 1);
        unsigned long long nBytes = pArray->nSize;
        if (nBytes)
            memcpy(pNew, pArray->pData, nBytes);
        pArray->pAllocator->Free(pArray->pData);
        pArray->pData = pNew;
        pArray->nCapacity = nNew;
    }
}
