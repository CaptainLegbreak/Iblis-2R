// 0x0000000140E6E6E0
void sub_0000000140E6E6E0(char* pDst, long long nStride, const int* pValue)
{
    for (unsigned long long n = 4; n; --n)
    {
        *reinterpret_cast<int*>(pDst) = *pValue;
        pDst += nStride;
    }
}
