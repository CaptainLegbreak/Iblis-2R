// Writes a 64-bit id field: a zero id goes out as the field's default (slot 9 with the inline value when the field
// has one, otherwise slot 10 with the value its pointer holds); any other id goes out through slot 11 together with
// what 0x14136E840 makes of it.
struct Id_141372840
{
    unsigned int nHigh;                     // 0x00
    unsigned int nLow;                      // 0x04
};
struct Field_141372840
{
    char pad00[0x38];
    void** ppDefault;                       // 0x38
    void* pInline;                          // 0x40
    bool bInline;                           // 0x48
};
struct Sink_141372840;
struct SinkVtbl_141372840
{
    void* aSlots[9];
    void (*pfnWriteInline)(Sink_141372840* pSink, void* pContext, void* pValue);       // 0x48
    void (*pfnWriteDefault)(Sink_141372840* pSink, void* pContext, void* pValue);      // 0x50
    void (*pfnWriteId)(Sink_141372840* pSink, void* pContext, unsigned long long nId, void* pName);   // 0x58
};
struct Sink_141372840
{
    const SinkVtbl_141372840* pVtbl;
};
struct Writer_141372840
{
    char pad00[0x30];
    Sink_141372840 tSink;                   // 0x30
};
void* sub_000000014136E840(unsigned long long nKey);   // 0x000000014136E840

struct Visitor_141372840
{
    void* pVtbl;                            // 0x00
    Writer_141372840* pWriter;              // 0x08
    void* pContext;                         // 0x10

    void Visit(const Id_141372840* pId, const Field_141372840* pField);
};

// 0x0000000141372840
void Visitor_141372840::Visit(const Id_141372840* pId, const Field_141372840* pField)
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
    Sink_141372840* pSink = &pWriter->tSink;
    void (*pfnWriteId)(Sink_141372840*, void*, unsigned long long, void*) = pSink->pVtbl->pfnWriteId;
    void* pName = sub_000000014136E840(((unsigned long long)nHigh << 32) | pId->nLow);
    pfnWriteId(pSink, pContext, ((unsigned long long)pId->nHigh << 32) | pId->nLow, pName);
}
