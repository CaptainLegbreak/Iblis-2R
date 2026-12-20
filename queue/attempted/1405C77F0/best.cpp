struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1405C77F0
{
    int aValues[5];
};

struct Record_1405C77F0
{
    Element_1405C77F0* pData;            // 0x00
    long long nSize;                     // 0x08
    unsigned long long nCapacity;        // 0x10 (top bit: inline storage)
    Element_1405C77F0 aInline[4];        // 0x18
    int nValue;                          // 0x68
};

// Copy-constructs a record in place: an array with four inline elements (moved to the heap when the source has
// more) and the trailing value.
// 0x00000001405C77F0
void sub_00000001405C77F0(void* pAllocator, Record_1405C77F0* pDst, const Record_1405C77F0* pSrc)
{
    pDst->nSize = 0;
    pDst->pData = pDst->aInline;
    pDst->nCapacity = 0x8000000000000004ull;
    const Element_1405C77F0* pEnd = pSrc->pData + pSrc->nSize;
    const Element_1405C77F0* pBegin = pSrc->pData;
    long long nCount = pEnd - pBegin;
    if (nCount)
    {
        Element_1405C77F0* pData = pDst->pData;
        if ((unsigned long long)nCount > 4)
        {
            pData = (Element_1405C77F0*)sub_0000000140BB4BD0()->Alloc(nCount * sizeof(Element_1405C77F0), 16);
            pDst->pData = pData;
            pDst->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
        }
        if (pBegin != pEnd)
        {
            long long nOffset = (char*)pData - (const char*)pBegin;
            do
            {
                *(Element_1405C77F0*)((const char*)pBegin + nOffset) = *pBegin;
            } while (++pBegin != pEnd);
        }
        pDst->nSize = nCount;
    }
    pDst->nValue = pSrc->nValue;
}
