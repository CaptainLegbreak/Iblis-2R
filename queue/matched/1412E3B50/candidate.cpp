// Writes a 64-bit id field: a zero id goes out as the field's default (slot 9 with the inline value when the field
// has one, otherwise slot 10 with the value its pointer holds); any other id goes out through slot 11 together with
// what 0x1412DFAF0 makes of it.
struct Id_1412E3B50
{
    unsigned int nHigh;                     // 0x00
    unsigned int nLow;                      // 0x04
};
struct Field_1412E3B50
{
    char pad00[0x38];
    void** ppDefault;                       // 0x38
    void* pInline;                          // 0x40
    bool bInline;                           // 0x48
};
struct Sink_1412E3B50;
struct SinkVtbl_1412E3B50
{
    void* aSlots[9];
    void (*pfnWriteInline)(Sink_1412E3B50* pSink, void* pContext, void* pValue);       // 0x48
    void (*pfnWriteDefault)(Sink_1412E3B50* pSink, void* pContext, void* pValue);      // 0x50
    void (*pfnWriteId)(Sink_1412E3B50* pSink, void* pContext, unsigned long long nId, void* pName);   // 0x58
};
struct Sink_1412E3B50
{
    const SinkVtbl_1412E3B50* pVtbl;
};
struct Writer_1412E3B50
{
    char pad00[0x30];
    Sink_1412E3B50 tSink;                   // 0x30
};
void* sub_00000001412DFAF0(unsigned long long nKey);   // 0x00000001412DFAF0

struct Visitor_1412E3B50
{
    void* pVtbl;                            // 0x00
    Writer_1412E3B50* pWriter;              // 0x08
    void* pContext;                         // 0x10

    void Visit(const Id_1412E3B50* pId, const Field_1412E3B50* pField);
};

// 0x00000001412E3B50
void Visitor_1412E3B50::Visit(const Id_1412E3B50* pId, const Field_1412E3B50* pField)
{
    unsigned int nHigh = pId->nHigh;
    if (nHigh == 0 && pId->nLow == 0)
    {
        if (pField->bInline)
            pWriter->tSink.pVtbl->pfnWriteInline(&pWriter->tSink, pContext, pField->pInline);
        else
            pWriter->tSink.pVtbl->pfnWriteDefault(&pWriter->tSink, pContext, *pField->ppDefault);
        return;
    }
    Sink_1412E3B50* pSink = &pWriter->tSink;
    void (*pfnWriteId)(Sink_1412E3B50*, void*, unsigned long long, void*) = pSink->pVtbl->pfnWriteId;
    void* pName = sub_00000001412DFAF0(((unsigned long long)nHigh << 32) | pId->nLow);
    pfnWriteId(pSink, pContext, ((unsigned long long)pId->nHigh << 32) | pId->nLow, pName);
}
