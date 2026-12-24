struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140558C40
{
    int aValues[5];
};

struct Record_140558C40
{
    Element_140558C40* pData;            // 0x00
    long long nSize;                     // 0x08
    unsigned long long nCapacity;        // 0x10 (top bit: inline storage)
    Element_140558C40 aInline[4];        // 0x18
    int nValue;                          // 0x68
};

// Copy-constructs a record in place: an array with four inline elements (moved to the heap when the source has
// more) and the trailing value.
// 0x0000000140558C40
void sub_0000000140558C40(void* pAllocator, Record_140558C40* pDst, const Record_140558C40* pSrc)
{
    pDst->nSize = 0;
    pDst->pData = pDst->aInline;
    pDst->nCapacity = 0x8000000000000004ull;
    const Element_140558C40* pEnd = pSrc->pData + pSrc->nSize;
    const Element_140558C40* pBegin = pSrc->pData;
    long long nCount = pEnd - pBegin;
    if (nCount)
    {
        Element_140558C40* pData = pDst->pData;
        if ((unsigned long long)nCount > 4)
        {
            pData = (Element_140558C40*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(Element_140558C40), 16);
            pDst->pData = pData;
            pDst->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
        }
        if (pBegin != pEnd)
        {
            long long nOffset = (char*)pData - (const char*)pBegin;
            do
            {
                *(Element_140558C40*)((const char*)pBegin + nOffset) = *pBegin;
            } while (++pBegin != pEnd);
        }
        pDst->nSize = nCount;
    }
    pDst->nValue = pSrc->nValue;
}
