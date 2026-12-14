struct Span_140FCAF70
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Span_140FCAF70() : pData(0), nCount(0), nStride(0) {}
};

struct View_140FCAF70
{
    Span_140FCAF70 tSpan;                   // 0x00
    int nType;                              // 0x10
    int nExtra;                             // 0x14
};

struct Visitor_140FCAF70
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Visit(Span_140FCAF70 tSpan) = 0;   // slot 12
};

// Narrows a strided view to the elements [nStart, nEnd) and hands the span to the visitor;
// views of any type other than 0x21 are passed on as an empty span.
// 0x0000000140FCAF70
void sub_0000000140FCAF70(void* pThis, const View_140FCAF70& tSource, unsigned int nStart, unsigned int nEnd, Visitor_140FCAF70* pVisitor)
{
    (void)pThis;
    Span_140FCAF70 tSpan = tSource.tSpan;
    View_140FCAF70 tView = tSource;
    tView.tSpan.nCount = nEnd - nStart;
    tView.tSpan.pData = tSpan.pData + tSpan.nStride * nStart;
    pVisitor->Visit(tView.nType == 0x21 ? tView.tSpan : Span_140FCAF70());
}
