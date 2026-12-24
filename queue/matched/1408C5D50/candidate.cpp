struct Unk1408C5D50
{
    char unk0x00[0x4E4];
    int n4E4;                               // 0x4E4
};

void sub_0000000140E64C50(void* pDst, void* pSrc, int* pValue);   // 0x0000000140E64C50

// 0x00000001408C5D50
void sub_00000001408C5D50(Unk1408C5D50* pThis, void* pUnused, char* pTarget, char* pSource)
{
    int nValue = pThis->n4E4;
    sub_0000000140E64C50(pTarget + 0x10, pSource + 0x10, &nValue);
}
