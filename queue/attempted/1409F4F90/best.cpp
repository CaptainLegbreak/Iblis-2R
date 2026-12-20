extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Allocator_1409F4F90
{
    void* pContext;                                                                         // 0x00
    void* (*Allocate)(Allocator_1409F4F90* pAllocator, int nSize);                         // 0x08
    void (*Free)(Allocator_1409F4F90* pAllocator, void* pMemory);                          // 0x10
    void* (*Reallocate)(Allocator_1409F4F90* pAllocator, int nOldSize, int nNewSize, void* pMemory);   // 0x18
};

struct Buffer_1409F4F90
{
    Allocator_1409F4F90* pAllocator;    // 0x00
    int* pError;                        // 0x08
    unsigned long long nElementSize;    // 0x10
    unsigned long long nCount;          // 0x18
    unsigned long long n20;             // 0x20
    unsigned long long nLimit;          // 0x28
    long long nBytes;                   // 0x30
    void* pData;                        // 0x38
};

inline void SetError_1409F4F90(int* pError, int nError)
{
    if (pError && *pError == 0)
        *pError = nError;
}

inline int Resize_1409F4F90(Allocator_1409F4F90* pAllocator, void** ppData, int nOldSize, int nNewSize)
{
    int nError = 0;
    void* pOld = *ppData;
    if (nOldSize < 0 || nNewSize < 0)
    {
        *ppData = pOld;
        return 0x40;
    }
    if (nNewSize != 0)
    {
        void* pNew;
        if (nOldSize == 0)
        {
            pNew = pAllocator->Allocate(pAllocator, nNewSize);
            nError = pNew ? nError : 0x40;
        }
        else
        {
            pNew = pAllocator->Reallocate(pAllocator, nOldSize, nNewSize, pOld);
            if (!pNew)
            {
                *ppData = pOld;
                return 0x40;
            }
        }
        if (!nError && nNewSize > nOldSize)
            memset(static_cast<char*>(pNew) + nOldSize, 0, nNewSize - nOldSize);
        *ppData = pNew;
        return nError;
    }
    if (pOld)
        pAllocator->Free(pAllocator, pOld);
    *ppData = nullptr;
    return 0;
}

// Resizes the buffer to nCount elements, zeroing new bytes; reports failures through the error slot.
// 0x00000001409F4F90
bool sub_00000001409F4F90(Buffer_1409F4F90* pBuffer, unsigned long long nCount)
{
    unsigned long long nBytes = pBuffer->nElementSize * nCount;
    Allocator_1409F4F90* pAllocator = pBuffer->pAllocator;
    if (nCount <= 0x7FFFFFFF / pBuffer->nElementSize
        && !Resize_1409F4F90(pAllocator, &pBuffer->pData, static_cast<int>(pBuffer->nBytes), static_cast<int>(nBytes)))
    {
        pBuffer->nCount = nCount;
        pBuffer->nBytes = nBytes;
        if (pBuffer->nLimit > nCount)
        {
            SetError_1409F4F90(pBuffer->pError, 0x82);
            pBuffer->nLimit = nCount;
            return false;
        }
        return true;
    }
    SetError_1409F4F90(pBuffer->pError, 0x40);
    return false;
}
