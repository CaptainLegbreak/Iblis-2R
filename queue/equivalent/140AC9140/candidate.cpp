struct Span_0000000140AC9140
{
    void* pFirst;
    void* pSecond;

    Span_0000000140AC9140& operator=(const Span_0000000140AC9140& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        return *this;
    }
};

struct Range_0000000140AC9140
{
    char aPad00[0x30];
    void* p30;                              // +0x30
    char aPad38[0x8];
    Span_0000000140AC9140 t40;              // +0x40
    Span_0000000140AC9140 t50;              // +0x50
    Span_0000000140AC9140 t60;              // +0x60
    char aPad70[0x10];
    bool b80;                               // +0x80
    bool b81;                               // +0x81
};

// 0x0000000140AC9140
Range_0000000140AC9140* sub_0000000140AC9140(Range_0000000140AC9140* pRange, bool bEnable)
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
