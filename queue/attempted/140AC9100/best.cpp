struct Span_0000000140AC9100
{
    void* pFirst;
    void* pSecond;

    Span_0000000140AC9100& operator=(const Span_0000000140AC9100& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        return *this;
    }
};

struct Range_0000000140AC9100
{
    char aPad00[0x30];
    void* p30;                              // +0x30
    char aPad38[0x8];
    Span_0000000140AC9100 t40;              // +0x40
    Span_0000000140AC9100 t50;              // +0x50
    Span_0000000140AC9100 t60;              // +0x60
    char aPad70[0x10];
    bool b80;                               // +0x80
    bool b81;                               // +0x81
};

// 0x0000000140AC9100
Range_0000000140AC9100* sub_0000000140AC9100(Range_0000000140AC9100* pRange, bool bEnable)
{
    pRange->b81 = bEnable;
    if (bEnable)
    {
        pRange->t50 = pRange->t40;
    }
    else
    {
        pRange->t50.pSecond = pRange->p30;
        pRange->t50.pFirst = nullptr;
    }
    return pRange;
}
