struct Span_0000000140A4F3B0
{
    void* pFirst;
    void* pSecond;

    Span_0000000140A4F3B0& operator=(const Span_0000000140A4F3B0& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        return *this;
    }
};

struct Range_0000000140A4F3B0
{
    char aPad00[0x30];
    void* p30;                              // +0x30
    char aPad38[0x8];
    Span_0000000140A4F3B0 t40;              // +0x40
    Span_0000000140A4F3B0 t50;              // +0x50
    Span_0000000140A4F3B0 t60;              // +0x60
    char aPad70[0x10];
    bool b80;                               // +0x80
    bool b81;                               // +0x81
};

// 0x0000000140A4F3B0
Range_0000000140A4F3B0* sub_0000000140A4F3B0(Range_0000000140A4F3B0* pRange, bool bEnable)
{
    pRange->b80 = bEnable;
    if (bEnable)
    {
        pRange->t60.pSecond = pRange->p30;
        pRange->t60.pFirst = nullptr;
    }
    else
    {
        pRange->t60 = pRange->t40;
    }
    return pRange;
}
