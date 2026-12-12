extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
// 0x0000000140E6F0E0
void sub_0000000140E6F0E0(unsigned char* pDst, long long nStride, const unsigned char* pAbove, const unsigned char* pLeft)
{
    int nSum = 0;
    for (int i = 0; i < 4; i++)
        nSum += pLeft[i];
    int nDc = (nSum + 2) / 4;
    for (int r = 0; r < 4; r++)
    {
        memset(pDst, nDc, 4);
        pDst += nStride;
    }
}
