// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

// A 40-byte element, copied as a whole.
struct Element_1404783F0
{
    unsigned long long aWords[5];
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_1404783F0
{
    Element_1404783F0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nRaw;                     // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
};

// Grows the storage to at least the requested count (by half again, or exactly the request when that is more),
// copies the elements over and frees the old storage when the array owned it.
// 0x00000001404783F0
void sub_00000001404783F0(Array_1404783F0* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        Element_1404783F0* pData = (Element_1404783F0*)pAllocator->pVtbl->Alloc(pAllocator, nCapacity * sizeof(Element_1404783F0), 16);
        Element_1404783F0* pOut = pData;
        for (Element_1404783F0* pOld = pArray->pData, *pEnd = pOld + pArray->nSize; pOld != pEnd; ++pOld, ++pOut)
            *pOut = *pOld;
        if (pArray->nRaw >= 0)
        {
            Element_1404783F0* pOld = pArray->pData;
            IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
            pFree->pVtbl->Free(pFree, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
