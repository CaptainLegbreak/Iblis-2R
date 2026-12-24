extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_140FA0040
{
    int a;
    int b;
    int c;
};

struct Span_140FA0040
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// Clears a strided span of 12-byte values: one memset when packed, else an element loop. The zero, the index
// start and the memset value share one register in the original, so they are written as one variable here.
// 0x0000000140FA0040
void sub_0000000140FA0040(Span_140FA0040* pSpan)
{
    if (!pSpan->pData || !pSpan->nCount)
        return;
    unsigned int i = 0;
    if (pSpan->nStride != sizeof(Value_140FA0040))
    {
        if (i < pSpan->nCount)
        {
            Value_140FA0040 tZero = { (int)i, (int)i, (int)i };
            do
            {
                *reinterpret_cast<Value_140FA0040*>(pSpan->pData + i * pSpan->nStride) = tZero;
            } while (++i < pSpan->nCount);
        }
    }
    else
    {
        memset(pSpan->pData, i, pSpan->nCount * (unsigned int)sizeof(Value_140FA0040));
    }
}
