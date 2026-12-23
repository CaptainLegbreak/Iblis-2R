struct Bitmap_140A15AA0;
unsigned int sub_0000000140A15AA0(Bitmap_140A15AA0* pThis, unsigned int nCount);   // 0x0000000140A15AA0
struct D2Object140A20C50Strc
{
    char pUnused00[0x78];
    unsigned int nStride;
    char pUnused7C[0x4C];
    char pIndex[0x10];
};

// Looks the key up and gives its byte offset (index times stride) in both outputs.
// 0x0000000140A20C50
bool sub_0000000140A20C50(D2Object140A20C50Strc* pObject, unsigned long long* pOffset, unsigned long long* pSecond, int nKey)
{
    unsigned int nIndex = sub_0000000140A15AA0((Bitmap_140A15AA0*)pObject->pIndex, nKey);
    if (nIndex == (unsigned int)-1)
    {
        return false;
    }
    unsigned long long nOffset = (unsigned long long)pObject->nStride * nIndex;
    *pOffset = nOffset;
    *pSecond = nOffset;
    return true;
}
