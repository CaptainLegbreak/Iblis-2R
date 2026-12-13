struct Span_140685D40
{
    void* pBegin;
    void* pEnd;
};

struct Owner_140685D40
{
    unsigned char aUnknown000[0x558];
    Span_140685D40 tSpan;                   // 0x558
    unsigned char aUnknown568[0x18];
    void* pContext;                         // 0x580
    unsigned char aUnknown588[0x6A8 - 0x588];
    unsigned int nLow;                      // 0x6A8
    unsigned int nHigh;                     // 0x6AC
};

int sub_00000001404C52A0(Span_140685D40* pSpan, void* pContext);   // 0x00000001404C52A0

// 0x0000000140685D40
void sub_0000000140685D40(Owner_140685D40* pOwner, int* pResult)
{
    Span_140685D40 tSpan;
    tSpan.pBegin = pOwner->tSpan.pBegin;
    tSpan.pEnd = pOwner->tSpan.pEnd;
    *pResult = sub_00000001404C52A0(&tSpan, pOwner->pContext);
    if (pOwner->nLow > pOwner->nHigh)
    {
        const unsigned int nLow = pOwner->nLow;
        pOwner->nLow = pOwner->nHigh;
        pOwner->nHigh = nLow;
    }
}
