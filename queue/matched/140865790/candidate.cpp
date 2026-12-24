struct Object_1408662E0
{
    char aData[0x68];
};

struct Array_0000000140865790
{
    Object_1408662E0* pData;        // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_00000001408662E0(Object_1408662E0* pObject);   // 0x00000001408662E0

// Destroys every element and empties the array (its storage is kept).
// 0x0000000140865790
void sub_0000000140865790(Array_0000000140865790* pArray)
{
    Object_1408662E0* pEnd = pArray->pData + pArray->nCount;
    for (Object_1408662E0* p = pArray->pData; p != pEnd; ++p)
        sub_00000001408662E0(p);
    pArray->nCount = 0;
}
