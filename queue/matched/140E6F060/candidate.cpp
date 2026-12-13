// Fills a 8x8 block of bytes with 128, one row per stride (a DC-128 intra predictor).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// 0x0000000140E6F060
void sub_0000000140E6F060(unsigned char* pDest, long long nStride)
{
    for (int nRow = 0; nRow < 8; ++nRow)
    {
        memset(pDest, 128, 8);
        pDest += nStride;
    }
}
