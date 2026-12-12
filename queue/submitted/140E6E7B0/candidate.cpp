// Horizontal 8x8 prediction: every row of the block is filled with its left neighbour.
extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// 0x0000000140E6E7B0
void sub_0000000140E6E7B0(unsigned char* pDst, long long nStride, const unsigned char* pAbove, const unsigned char* pLeft)
{
    for (int nRow = 0; nRow < 8; ++nRow)
    {
        memset(pDst, pLeft[nRow], 8);
        pDst += nStride;
    }
}
