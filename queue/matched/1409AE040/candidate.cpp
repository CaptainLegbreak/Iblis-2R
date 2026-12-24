struct Bitmap_1409A2E90;
unsigned int sub_00000001409A2E90(Bitmap_1409A2E90* pThis, unsigned int nCount);   // 0x00000001409A2E90
struct D2Object1409AE040Strc
{
    char pUnused00[0x78];
    unsigned int nStride;
    char pUnused7C[0x4C];
    char pIndex[0x10];
};

// Looks the key up and gives its byte offset (index times stride) in both outputs.
// 0x00000001409AE040
bool sub_00000001409AE040(D2Object1409AE040Strc* pObject, unsigned long long* pOffset, unsigned long long* pSecond, int nKey)
{
    unsigned int nIndex = sub_00000001409A2E90((Bitmap_1409A2E90*)pObject->pIndex, nKey);
    if (nIndex == (unsigned int)-1)
    {
        return false;
    }
    unsigned long long nOffset = (unsigned long long)pObject->nStride * nIndex;
    *pOffset = nOffset;
    *pSecond = nOffset;
    return true;
}
