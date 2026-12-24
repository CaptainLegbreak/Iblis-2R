extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_140F88E50
{
    float a;
    float b;
    float c;

    Value_140F88E50(float x, float y, float z) : a(x), b(y), c(z) {}
};

struct Span_140F88E50
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// Clears a strided span of 12-byte values: one memset when packed, else an element loop.
// 0x0000000140F88E50
void sub_0000000140F88E50(Span_140F88E50* pSpan)
{
    if (!pSpan->pData || !pSpan->nCount)
        return;

    if (pSpan->nStride != sizeof(Value_140F88E50))
    {
        for (unsigned int i = 0; i < pSpan->nCount; ++i)
            *reinterpret_cast<Value_140F88E50*>(pSpan->pData + i * pSpan->nStride) = Value_140F88E50(0.0f, 0.0f, 0.0f);
    }
    else
    {
        memset(pSpan->pData, 0, pSpan->nCount * (unsigned int)sizeof(Value_140F88E50));
    }
}
