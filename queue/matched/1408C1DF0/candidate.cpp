struct Element_1408C1DF0
{
    char aData[0x10];    // 0x00
};

struct Array_1408C1DF0
{
    Element_1408C1DF0 aItems[0x4];   // 0x00
};

void* sub_00000001402DCFB0(void* pElement);   // 0x00000001402DCFB0

// 0x00000001408C1DF0
Array_1408C1DF0* sub_00000001408C1DF0(Array_1408C1DF0* pArray)
{
    Element_1408C1DF0* pElement = pArray->aItems;
    unsigned long long nCount = 0x4;
    while (nCount--)
    {
        sub_00000001402DCFB0(pElement);
        pElement++;
    }
    return pArray;
}
