#include <new>

struct Element_14085FAC0
{
    char aData[0x268];   // 0x00
};

struct Array_14085FAC0
{
    Element_14085FAC0 aItems[4];   // 0x00
};

struct Object_14085FB50
{
    Object_14085FB50();   // 0x000000014085FB50
};

// 0x000000014085FAC0
Array_14085FAC0* sub_000000014085FAC0(Array_14085FAC0* pArray)
{
    Element_14085FAC0* pElement = pArray->aItems;
    unsigned long long nCount = 4;
    while (nCount--)
    {
        new (pElement) Object_14085FB50();
        pElement++;
    }
    return pArray;
}
