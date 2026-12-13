struct D2HandlerStrc
{
    virtual void v00();
    virtual void Handle(void* pArg, void* pValue);   // 0x08
};

struct D2SourceStrc
{
    char pad0x00[0x18];
    void* pValue;                           // 0x18
};

// The handler word holds either the handler itself or, with bit 0 set, a tagged pointer to it.
// 0x000000014113CDA0
void sub_000000014113CDA0(void* pUnused, void* pArg, D2SourceStrc* pSource, unsigned long long* pHandlerWord)
{
    D2HandlerStrc* pHandler = (D2HandlerStrc*)pHandlerWord;
    if (*(unsigned char*)pHandlerWord & 1)
        pHandler = (D2HandlerStrc*)(*pHandlerWord & ~1ull);
    pHandler->Handle(pArg, pSource->pValue);
}
