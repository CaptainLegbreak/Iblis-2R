// A strided span: element i is at pData + i * nStride.
struct Span_140FCBAA0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A span with the kind of its elements.
struct View_140FCBAA0
{
    Span_140FCBAA0 tSpan;                   // 0x00
    int nKind;                              // 0x10
    int nExtra;                             // 0x14
};

struct Sink_140FCBAA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual bool Write(Span_140FCBAA0* pSpan, int nSlot, void* pContext);
};

struct Object_140FCBAA0
{
    char unk0x00[0x38];
    int nSlot;                              // 0x38
};

// Hands elements nFirst..nEnd of a kind-0x21 view to the sink; false when the view is of another kind or empty.
// 0x0000000140FCBAA0
bool sub_0000000140FCBAA0(Object_140FCBAA0* pObject, void* pContext, View_140FCBAA0 tView, unsigned int nFirst, unsigned int nEnd, Sink_140FCBAA0* pSink)
{
    View_140FCBAA0 tRange = tView;
    tRange.tSpan.pData += nFirst * tRange.tSpan.nStride;
    tRange.tSpan.nCount = nEnd - nFirst;
    if (tRange.nKind == 0x21)
    {
        Span_140FCBAA0 tCopy = tRange.tSpan;
        if (tCopy.pData && tCopy.nCount)
            return pSink->Write(&tCopy, pObject->nSlot, pContext);
    }
    return false;
}
