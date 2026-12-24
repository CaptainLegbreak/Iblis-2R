#include <new>

struct Element_1407EE870
{
    char aData[0x268];   // 0x00
};

struct Array_1407EE870
{
    Element_1407EE870 aItems[4];   // 0x00
};

struct Object_1407EE900
{
    Object_1407EE900();   // 0x00000001407EE900
};

// 0x00000001407EE870
Array_1407EE870* sub_00000001407EE870(Array_1407EE870* pArray)
{
    Element_1407EE870* pElement = pArray->aItems;
    unsigned long long nCount = 4;
    while (nCount--)
    {
        new (pElement) Object_1407EE900();
        pElement++;
    }
    return pArray;
}
