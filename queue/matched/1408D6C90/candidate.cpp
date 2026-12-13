struct Element_00000001408D6C90
{
    char aData[0x68];
};

struct Array_00000001408D6C90
{
    Element_00000001408D6C90* pData;        // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_00000001408D77E0(Element_00000001408D6C90* pElement);   // 0x00000001408D77E0

// Destroys every element and empties the array (its storage is kept).
// 0x00000001408D6C90
void sub_00000001408D6C90(Array_00000001408D6C90* pArray)
{
    Element_00000001408D6C90* pEnd = pArray->pData + pArray->nCount;
    for (Element_00000001408D6C90* p = pArray->pData; p != pEnd; ++p)
        sub_00000001408D77E0(p);
    pArray->nCount = 0;
}
