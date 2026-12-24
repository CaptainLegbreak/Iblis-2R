struct Block_140DEA450 { int n[4]; };

// 0x0000000140DEA450
void sub_0000000140DEA450(char* pDst, long long nStride, const Block_140DEA450* pValue)
{
    for (unsigned long long n = 16; n; --n)
    {
        *reinterpret_cast<Block_140DEA450*>(pDst) = *pValue;
        pDst += nStride;
    }
}
