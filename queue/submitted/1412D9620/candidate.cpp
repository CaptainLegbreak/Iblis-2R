// Appends {*pKey, *pValue} to an engine array of 16-byte entries, growing it by half when full.
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
struct IAllocator_415AEB00;
struct AllocatorVtbl_14009C760
{
    void* slots[1];
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots10[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_14009C760* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Element_1412D9620
{
    void* nKey; // 0x00
    void* pValue;      // 0x08

    Element_1412D9620& operator=(const Element_1412D9620& tOther)
    {
        nKey = tOther.nKey;
        pValue = tOther.pValue;
        return *this;
    }
};

struct Array_1412D9620
{
    Element_1412D9620* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired)
                nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            IAllocator_415AEB00* pAlloc = sub_0000000140B3AC60();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAlloc->pVtbl->Allocate;
            Element_1412D9620* pNew = (Element_1412D9620*)pfnAlloc(pAlloc, nNewCapacity * 16, 16);
            Element_1412D9620* pDest = pNew;
            for (Element_1412D9620 *pSrc = pData, *pEnd = pData + nCount; pSrc != pEnd; ++pSrc, ++pDest)
                *pDest = *pSrc;
            if (!bNotOwned)
            {
                Element_1412D9620* pOld = pData;
                IAllocator_415AEB00* pFreeAlloc = sub_0000000140B3AC60();
                pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void sub_00000001412D9620(void* const* pKey, void* const* pValue);
};

// 0x00000001412D9620
void Array_1412D9620::sub_00000001412D9620(void* const* pKey, void* const* pValue)
{
    if (nCount == nCapacity)
        Reserve(nCapacity + 1);
    Element_1412D9620* pEntry = &AtL(pData, nCount);
    pEntry->nKey = *pKey;
    pEntry->pValue = *pValue;
    ++nCount;
}
