struct Row_140E6E750 { void* a; void* b; void* c; void* d; };

// 0x0000000140E6E750
void sub_0000000140E6E750(char* pDst, unsigned long long nStride, const Row_140E6E750* pSrc)
{
    for (unsigned long long n = 32; n; --n)
    {
        *reinterpret_cast<Row_140E6E750*>(pDst) = *pSrc;
        pDst += nStride;
    }
}
