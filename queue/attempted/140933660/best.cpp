void sub_00000001403264A0(void* pElement);   // 0x00000001403264A0
struct Element_140933660 { char aData[0x10]; };
struct Array_140933660 { Element_140933660 aItems[0x4]; };
// 0x0000000140933660
Array_140933660* sub_0000000140933660(Array_140933660* pArray)
{
    Element_140933660* p = pArray->aItems;
    long long n = 4;
    do { sub_00000001403264A0(p); ++p; --n; } while (n >= 1);
    return pArray;
}
