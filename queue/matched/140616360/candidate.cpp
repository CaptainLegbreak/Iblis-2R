struct Span_140616360
{
    void* pBegin;
    void* pEnd;
};

struct Owner_140616360
{
    unsigned char aUnknown000[0x558];
    Span_140616360 tSpan;                   // 0x558
    unsigned char aUnknown568[0x18];
    void* pContext;                         // 0x580
    unsigned char aUnknown588[0x6A8 - 0x588];
    unsigned int nLow;                      // 0x6A8
    unsigned int nHigh;                     // 0x6AC
};

int sub_0000000140479320(Span_140616360* pSpan, void* pContext);   // 0x0000000140479320

// 0x0000000140616360
void sub_0000000140616360(Owner_140616360* pOwner, int* pResult)
{
    Span_140616360 tSpan;
    tSpan.pBegin = pOwner->tSpan.pBegin;
    tSpan.pEnd = pOwner->tSpan.pEnd;
    *pResult = sub_0000000140479320(&tSpan, pOwner->pContext);
    if (pOwner->nLow > pOwner->nHigh)
    {
        const unsigned int nLow = pOwner->nLow;
        pOwner->nLow = pOwner->nHigh;
        pOwner->nHigh = nLow;
    }
}
