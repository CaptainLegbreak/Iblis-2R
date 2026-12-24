struct Row_140DEA480 { void* a; void* b; void* c; void* d; };

// 0x0000000140DEA480
void sub_0000000140DEA480(char* pDst, unsigned long long nStride, const Row_140DEA480* pSrc)
{
    for (unsigned long long n = 32; n; --n)
    {
        *reinterpret_cast<Row_140DEA480*>(pDst) = *pSrc;
        pDst += nStride;
    }
}
