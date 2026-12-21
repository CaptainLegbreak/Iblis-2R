// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

// A 24-byte element: four ints and a pointer.
struct Element_1406030C0
{
    int n00;
    int n04;
    int n08;
    int n0C;
    void* p10;

    Element_1406030C0& operator=(const Element_1406030C0& o) { n00 = o.n00; n04 = o.n04; n08 = o.n08; n0C = o.n0C; p10 = o.p10; return *this; }
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_1406030C0
{
    Element_1406030C0* pData;               // 0x00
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
// 0x00000001406030C0
void sub_00000001406030C0(Array_1406030C0* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        Element_1406030C0* pData = (Element_1406030C0*)pAllocator->pVtbl->Alloc(pAllocator, nCapacity * sizeof(Element_1406030C0), 16);
        Element_1406030C0* pOut = pData;
        for (Element_1406030C0* pOld = pArray->pData, *pEnd = pOld + pArray->nSize; pOld != pEnd; ++pOld, ++pOut)
            *pOut = *pOld;
        if (pArray->nRaw >= 0)
        {
            Element_1406030C0* pOld = pArray->pData;
            IAllocator_415AEB00* pFree = sub_0000000140BB4BD0();
            pFree->pVtbl->Free(pFree, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
