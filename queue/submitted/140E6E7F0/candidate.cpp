extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

// 0x0000000140E6E7F0
void sub_0000000140E6E7F0(unsigned char* pDest, long long nStride, void* pUnused, const unsigned char* pValues)
{
    for (long long i = 0; i < 16; ++i)
    {
        memset(pDest, pValues[i], 16);
        pDest += nStride;
    }
}
