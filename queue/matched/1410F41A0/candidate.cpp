struct Element_1410F41A0
{
    unsigned char aData[0x28];
};
void sub_00000001410EEA20(Element_1410F41A0* pElement);   // 0x00000001410EEA20

struct Array_1410F41A0
{
    Element_1410F41A0* pData;
    unsigned long long nCount;
};

// Destroys every element and empties the array, keeping its storage.
// 0x00000001410F41A0
void sub_00000001410F41A0(Array_1410F41A0* pArray)
{
    Element_1410F41A0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1410F41A0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001410EEA20(pElement);
    pArray->nCount = 0;
}
