struct Element_140933660
{
    char aData[0x10];    // 0x00
};

struct Array_140933660
{
    Element_140933660 aItems[0x4];   // 0x00
};

void sub_00000001403264A0(Element_140933660* pElement);   // 0x00000001403264A0

// 0x0000000140933660
Array_140933660* sub_0000000140933660(Array_140933660* pArray)
{
    Element_140933660* pElement = pArray->aItems;
    unsigned long long nCount = 0x4;
    while (nCount--)
    {
        sub_00000001403264A0(pElement);
        pElement++;
    }
    return pArray;
}
