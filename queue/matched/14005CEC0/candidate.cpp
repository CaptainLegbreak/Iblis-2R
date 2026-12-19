extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the string's storage by half (at least to the requested capacity), copies the text and its terminator
// over, and frees the old storage when the string owned it.
// 0x000000014005CEC0
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired)
{
    if (nRequired > pString->nCapacity)
    {
        unsigned long long nCapacity = (pString->nCapacity >> 1) + pString->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pString->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        char* pData = (char*)pfnAlloc(pAllocator, nCapacity + 1, 0x10);
        if (pString->nSize + 1)
            memcpy(pData, pString->pData, pString->nSize + 1);
        if (!pString->bNotOwned)
        {
            char* pOld = pString->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pString->pData = pData;
        pString->bNotOwned = 0;
    }
}
