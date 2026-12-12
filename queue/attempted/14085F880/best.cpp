struct Element_14085F880
{
    char aData[0x60];    // 0x00
};

struct Array_14085F880
{
    Element_14085F880 aItems[0x15];   // 0x00
};

void sub_000000014083F030(Element_14085F880* pElement);   // 0x000000014083F030

// 0x000000014085F880
Array_14085F880* sub_000000014085F880(Array_14085F880* pArray)
{
    for (int i = 0; i < 0x15; i++)
    {
        sub_000000014083F030(&pArray->aItems[i]);
    }
    return pArray;
}
