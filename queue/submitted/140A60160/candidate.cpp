extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef unsigned long long Size;

struct IAllocator;
struct IAllocatorVTable
{
    void (*pfReserved0)(IAllocator*);
    void* (*pfAlloc)(IAllocator* pThis, Size nSize, Size nAlign);
    void (*pfReserved[2])(IAllocator*);
    void (*pfFree)(IAllocator* pThis, void* pMemory);
};
struct IAllocator
{
    const IAllocatorVTable* pVtbl;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct CharVector_140A60160
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own
};

// Allocates storage from the game's allocator.
inline void* Allocate(Size nSize)
{
    IAllocator* pAllocator = ((IAllocator*)FOG_GetAllocator());
    auto pfAlloc = pAllocator->pVtbl->pfAlloc;
    return pfAlloc(pAllocator, nSize, 0x10);
}

// Copies [pFirst, pLast) over existing characters and returns the end of the copy.
inline char* CopyRange(const char* pFirst, const char* pLast, char* pDest)
{
    Size nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount);
    return pDest + nCount;
}

// Constructs copies of [pFirst, pLast) in uninitialised storage at pDest.
inline void ConstructRange(const char* pFirst, const char* pLast, char* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Copy-assigns a character vector.
// 0x0000000140A60160
CharVector_140A60160* sub_0000000140A60160(CharVector_140A60160* pThis, const CharVector_140A60160* pOther)
{
    if (pThis != pOther)
    {
        if (pOther->nSize <= pThis->nSize)
        {
            CopyRange(pOther->pData, pOther->pData + pOther->nSize, pThis->pData);
            pThis->nSize = pOther->nSize;
        }
        else if (pOther->nSize <= pThis->nCapacity)
        {
            char* pData = pThis->pData;
            Size nOldSize = pThis->nSize;
            memcpy(pData, pOther->pData, nOldSize);
            ConstructRange(pOther->pData + pThis->nSize, pOther->pData + pOther->nSize, pData + nOldSize);
            pThis->nSize = pOther->nSize;
        }
        else
        {
            if (!pThis->bNotOwned)
            {
                void* pMemory = pThis->pData;
                IAllocator* pAllocator = ((IAllocator*)FOG_GetAllocator());
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pThis->pData = nullptr;
            }
            char* pNewData = (char*)Allocate(pOther->nSize);
            ConstructRange(pOther->pData, pOther->pData + pOther->nSize, pNewData);
            pThis->nSize = pOther->nSize;
            pThis->nCapacity = pOther->nSize;
            pThis->bNotOwned = false;
            pThis->pData = pNewData;
        }
    }
    return pThis;
}
