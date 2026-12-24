struct Element_14081B740;
struct GrowArray_14081B740;
Element_14081B740* sub_000000014081B740(GrowArray_14081B740* pArray, const unsigned char* pFirst, const unsigned char* pSecond, const int* pValue);   // 0x000000014081B740

struct Holder_1407E3F10
{
    char aPadding[0xA0];
    char aTarget[8];
};

// 0x00000001407E3F10
Holder_1407E3F10* sub_00000001407E3F10(Holder_1407E3F10* pHolder, int nValue)
{
    char nSecond = 0;
    char nFirst = 2;
    sub_000000014081B740((GrowArray_14081B740*)pHolder->aTarget, (const unsigned char*)&nFirst, (const unsigned char*)&nSecond, &nValue);
    return pHolder;
}
