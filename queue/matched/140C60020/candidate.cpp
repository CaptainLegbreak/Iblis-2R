// Grows an array's capacity to one and a half times its old size (or the size asked for, when that is larger), keeps
// the flag in the capacity word's top bit, and allocates room for that many 0x158-byte elements.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_C60020
{
    void (*Slot0)(IAllocator_415AEB00*);
    void* (*pAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_C60020* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140C60020
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFlag : 1;
};

// 0x0000000140C60020
void* sub_0000000140C60020(Array_140C60020* pArray, unsigned long long nMinCapacity)
{
    unsigned long long nCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
    if (nCapacity < nMinCapacity)
        nCapacity = nMinCapacity;

    pArray->nCapacity = nCapacity;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pAlloc;
    return pfnAlloc(pAllocator, nCapacity * 0x158, 8);
}
