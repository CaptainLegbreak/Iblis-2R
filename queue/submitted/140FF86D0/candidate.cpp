extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_140FF86D0
{
    float a;
    float b;
    float c;
    Value_140FF86D0(float x, float y, float z) : a(x), b(y), c(z) {}
};

struct Span_140FF86D0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// Clears a strided span of 12-byte values: one memset when the stride is 12 or 16, else an element loop.
// 0x0000000140FF86D0
void sub_0000000140FF86D0(Span_140FF86D0* pSpan)
{
    if (!pSpan->pData || !pSpan->nCount)
        return;

    if (pSpan->nStride == 12 || pSpan->nStride == 16)
    {
        memset(pSpan->pData, 0, pSpan->nCount * pSpan->nStride);
    }
    else
    {
        for (unsigned int i = 0; i < pSpan->nCount; ++i)
        {
            *reinterpret_cast<Value_140FF86D0*>(pSpan->pData + i * pSpan->nStride) = Value_140FF86D0(0, 0, 0);
        }
    }
}
