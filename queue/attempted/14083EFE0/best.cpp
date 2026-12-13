struct Element_14083EFE0
{
    char aData[0x60];    // 0x00
};

struct Array_14083EFE0
{
    Element_14083EFE0 aItems[0x3];   // 0x00
};

void sub_000000014083F030(Element_14083EFE0* pElement);   // 0x000000014083F030

// 0x000000014083EFE0
Array_14083EFE0* sub_000000014083EFE0(Array_14083EFE0* pArray)
{
    Element_14083EFE0* pElement = pArray->aItems;
    unsigned long long nCount = 0x3;
    while (nCount--)
    {
        sub_000000014083F030(pElement);
        pElement++;
    }
    return pArray;
}
