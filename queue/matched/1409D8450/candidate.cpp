struct Desc_1409D8450
{
    unsigned int n00;               // 0x00
    unsigned int nWidth;            // 0x04
    unsigned int nHeight;           // 0x08
    unsigned int aReserved[2];      // 0x0C
};

void sub_00000001409D8320(void* pThis, Desc_1409D8450* pDesc);   // 0x00000001409D8320

// 0x00000001409D8450
void sub_00000001409D8450(void* pThis, unsigned int nWidth, unsigned int nHeight)
{
    if (nWidth == 0)
        nWidth = nHeight;
    else if (nHeight == 0)
        nHeight = nWidth;
    if (nWidth < 1)
        nWidth = 1;
    if (nHeight < 1)
        nHeight = 1;
    if (nWidth >= 0xFFFF)
        nWidth = 0xFFFF;
    if (nHeight >= 0xFFFF)
        nHeight = 0xFFFF;
    Desc_1409D8450 tDesc;
    tDesc.nWidth = nWidth << 6;
    tDesc.n00 = 0;
    tDesc.nHeight = nHeight << 6;
    tDesc.aReserved[0] = 0;
    tDesc.aReserved[1] = 0;
    sub_00000001409D8320(pThis, &tDesc);
}
