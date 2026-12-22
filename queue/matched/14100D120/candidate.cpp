extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_14100D120
{
    float a;
    float b;
    float c;

    Value_14100D120(float x, float y, float z) : a(x), b(y), c(z) {}
};

struct Span_14100D120
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// Clears a strided span of 12-byte values: one memset when packed, else an element loop.
// 0x000000014100D120
void sub_000000014100D120(Span_14100D120* pSpan)
{
    if (!pSpan->pData || !pSpan->nCount)
        return;

    if (pSpan->nStride != sizeof(Value_14100D120))
    {
        for (unsigned int i = 0; i < pSpan->nCount; ++i)
            *reinterpret_cast<Value_14100D120*>(pSpan->pData + i * pSpan->nStride) = Value_14100D120(0.0f, 0.0f, 0.0f);
    }
    else
    {
        memset(pSpan->pData, 0, pSpan->nCount * (unsigned int)sizeof(Value_14100D120));
    }
}
