// 0x00000001408D9C90  resizes an array of 0x1F0-byte elements: destroys the tail when shrinking,
// grows the capacity by half plus eight when needed, and constructs the new elements in place.

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct Element_1408D9C90
{
    char aData[0x1F0];
    Element_1408D9C90();   // 0x00000001408B9050
};

struct Array_1408D9C90
{
    Element_1408D9C90* pData;   // 0x00
    unsigned int nSize;         // 0x08
    unsigned int nCapacity;     // 0x0C
};

void sub_00000001408D27C0(Element_1408D9C90* pData, unsigned int nFirst, unsigned int nLast);   // 0x00000001408D27C0
bool sub_00000001408DCA10(Array_1408D9C90* pArray, unsigned int nCapacity);   // 0x00000001408DCA10

// 0x00000001408D9C90
bool sub_00000001408D9C90(Array_1408D9C90* pArray, unsigned int nNewSize)
{
    unsigned int nSize = pArray->nSize;
    if (nNewSize < nSize)
    {
        sub_00000001408D27C0(pArray->pData, nNewSize, nSize);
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
        if (nGrow < nNewSize || !sub_00000001408DCA10(pArray, nGrow))
            return false;
construct:
        int nDelta = nSize - nNewSize;
        if (nDelta < 0)
        {
            Element_1408D9C90* pElement = &pArray->pData[nNewSize];
            for (int i = nDelta; i < 0; ++i)
                new (pElement + i) Element_1408D9C90;
        }
    }
    pArray->nSize = nNewSize;
    return true;
}
