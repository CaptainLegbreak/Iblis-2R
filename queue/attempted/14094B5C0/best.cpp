// 0x000000014094B5C0  resizes an array of 0x1F0-byte elements: destroys the tail when shrinking,
// grows the capacity by half plus eight when needed, and constructs the new elements in place.

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Element_14094B5C0
{
    char aData[0x1F0];
    Element_14094B5C0();   // 0x000000014092A620
};

struct Array_14094B5C0
{
    Element_14094B5C0* pData;   // 0x00
    unsigned int nSize;         // 0x08
    unsigned int nCapacity;     // 0x0C
};

void sub_00000001409440F0(Element_14094B5C0* pData, unsigned int nFirst, unsigned int nLast);   // 0x00000001409440F0
bool sub_000000014094E340(Array_14094B5C0* pArray, unsigned int nCapacity);   // 0x000000014094E340

// 0x000000014094B5C0
bool sub_000000014094B5C0(Array_14094B5C0* pArray, unsigned int nNewSize)
{
    unsigned int nSize = pArray->nSize;
    if (nNewSize < nSize)
    {
        sub_00000001409440F0(pArray->pData, nNewSize, nSize);
    }
    else if (nNewSize > nSize)
    {
        unsigned int nCapacity = pArray->nCapacity;
        unsigned int nGrow;
        if (nCapacity == 0)
            nGrow = nNewSize;
        else if (nNewSize > nCapacity)
            nGrow = nNewSize == 0 ? 8 : nNewSize + 8 + (nNewSize >> 1);
        else
            goto construct;
        if (nGrow < nNewSize || !sub_000000014094E340(pArray, nGrow))
            return false;
construct:
        int nDelta = nSize - nNewSize;
        if (nDelta < 0)
        {
            Element_14094B5C0* pElement = &pArray->pData[(long long)nDelta + nNewSize];
            for (unsigned long long nCount = (unsigned int)-nDelta; nCount != 0; --nCount, ++pElement)
                new (pElement) Element_14094B5C0;
        }
    }
    pArray->nSize = nNewSize;
    return true;
}
