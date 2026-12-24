// 0x00000001410A0850  lane 2r-djd1
// Clears an array of 0x20-byte polymorphic elements in place: runs each element's virtual destructor, then sets the
// count to zero (the storage is kept).
struct Element_1410A0850
{
    virtual ~Element_1410A0850();
    char pad08[0x18];
};

struct Array_1410A0850
{
    Element_1410A0850* pData;      // +0x00
    unsigned long long nCount;     // +0x08
};

// 0x00000001410A0850
void sub_00000001410A0850(Array_1410A0850* pArray)
{
    Element_1410A0850* pEnd = pArray->pData + pArray->nCount;
    for (Element_1410A0850* p = pArray->pData; p != pEnd; ++p)
        p->~Element_1410A0850();
    pArray->nCount = 0;
}
