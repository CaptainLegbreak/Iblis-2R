// 0x0000000140987760  appends {*pKey, *pValue} to an engine array of 16-byte entries, growing it by half when full
// (the grow is the verified 0x1400AD4E0's, inlined, for this element size).
struct IAllocator_415AEB00;
struct AllocatorVtbl_1400AD4E0 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_1400AD4E0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Element_140987760
{
    unsigned int nKey;              // 0x00
    void* pValue;                   // 0x08

    Element_140987760& operator=(const Element_140987760& tOther)
    {
        nKey = tOther.nKey;
        pValue = tOther.pValue;
        return *this;
    }
};

struct Array_140987760
{
    Element_140987760* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired) nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long) = pAlloc->pVtbl->Allocate;
            Element_140987760* pNew = (Element_140987760*)pfnAlloc(pAlloc, nNewCapacity * 16, 16);
            Element_140987760* pDest = pNew;
            for (Element_140987760* pSrc = pData, *pEnd = pData + nCount; pSrc != pEnd; ++pSrc, ++pDest) *pDest = *pSrc;
            if (!bNotOwned)
            {
                Element_140987760* pOld = pData;
                IAllocator_415AEB00* pFreeAlloc = sub_0000000140BB4BD0();
                pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void sub_0000000140987760(const unsigned int* pKey, void* const* pValue);
};

// 0x0000000140987760
void Array_140987760::sub_0000000140987760(const unsigned int* pKey, void* const* pValue)
{
    if (nCount == nCapacity)
        Reserve(nCapacity + 1);
    Element_140987760* pEntry = &pData[nCount];
    pEntry->nKey = *pKey;
    pEntry->pValue = *pValue;
    ++nCount;
}
