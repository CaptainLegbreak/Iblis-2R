// 0x0000000141124F80  lane 2r-djd1
// Clears an array of 0x20-byte polymorphic elements in place: runs each element's virtual destructor, then sets the
// count to zero (the storage is kept).
struct Element_141124F80
{
    virtual ~Element_141124F80();
    char pad08[0x18];
};

struct Array_141124F80
{
    Element_141124F80* pData;      // +0x00
    unsigned long long nCount;     // +0x08
};

// 0x0000000141124F80
void sub_0000000141124F80(Array_141124F80* pArray)
{
    Element_141124F80* pEnd = pArray->pData + pArray->nCount;
    for (Element_141124F80* p = pArray->pData; p != pEnd; ++p)
        p->~Element_141124F80();
    pArray->nCount = 0;
}
