extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_141024310
{
    int a;
    int b;
    int c;
};

struct Span_141024310
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// Clears a strided span of 12-byte values: one memset when packed, else an element loop. The zero, the index
// start and the memset value share one register in the original, so they are written as one variable here.
// 0x0000000141024310
void sub_0000000141024310(Span_141024310* pSpan)
{
    if (!pSpan->pData || !pSpan->nCount)
        return;
    unsigned int i = 0;
    if (pSpan->nStride != sizeof(Value_141024310))
    {
        if (i < pSpan->nCount)
        {
            Value_141024310 tZero = { (int)i, (int)i, (int)i };
            do
            {
                *reinterpret_cast<Value_141024310*>(pSpan->pData + i * pSpan->nStride) = tZero;
            } while (++i < pSpan->nCount);
        }
    }
    else
    {
        memset(pSpan->pData, i, pSpan->nCount * (unsigned int)sizeof(Value_141024310));
    }
}
