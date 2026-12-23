struct Object_1408D77E0
{
    char aData[0x68];
};

struct Array_00000001408D6C90
{
    Object_1408D77E0* pData;        // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_00000001408D77E0(Object_1408D77E0* pObject);   // 0x00000001408D77E0

// Destroys every element and empties the array (its storage is kept).
// 0x00000001408D6C90
void sub_00000001408D6C90(Array_00000001408D6C90* pArray)
{
    Object_1408D77E0* pEnd = pArray->pData + pArray->nCount;
    for (Object_1408D77E0* p = pArray->pData; p != pEnd; ++p)
        sub_00000001408D77E0(p);
    pArray->nCount = 0;
}
