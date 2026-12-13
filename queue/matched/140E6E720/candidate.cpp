struct Block_140E6E720 { int n[4]; };

// 0x0000000140E6E720
void sub_0000000140E6E720(char* pDst, long long nStride, const Block_140E6E720* pValue)
{
    for (unsigned long long n = 16; n; --n)
    {
        *reinterpret_cast<Block_140E6E720*>(pDst) = *pValue;
        pDst += nStride;
    }
}
