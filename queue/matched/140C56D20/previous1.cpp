struct sub_0000000140C56D20_Handler
{
    virtual void Unknown00() = 0;
    virtual void Invoke(const int* pCode, void* pContext) = 0;
};

union sub_0000000140C56D20_HandlerSlot
{
    unsigned char nLow;
    unsigned long long nTagged;   // bit 0 set: a heap handler; clear: the handler is stored here
};

struct sub_0000000140C56D20_Context
{
    unsigned char aUnknown00[0x28];
    sub_0000000140C56D20_HandlerSlot handler;
};

struct sub_0000000140C56D20_Request
{
    unsigned char aUnknown00[8];
    sub_0000000140C56D20_Context context;
};

void sub_0000000140C81690(sub_0000000140C56D20_Request* pRequest, const char* szFormat, int nCode, sub_0000000140C56D20_Context* pContext);   // 0x0000000140C81690

// 0x0000000140C56D20
void sub_0000000140C56D20(sub_0000000140C56D20_Request* pRequest, const int* pCode)
{
    int nCode = *pCode;
    sub_0000000140C56D20_Context* pContext = &pRequest->context;
    sub_0000000140C81690(pRequest, "Failed to accept invite from %s", nCode, pContext);
    void* pHandler = &pContext->handler;
    if ((pContext->handler.nLow & 1) != 0)
    {
        pHandler = reinterpret_cast<void*>(*static_cast<unsigned long long*>(pHandler) & ~1ULL);
    }
    static_cast<sub_0000000140C56D20_Handler*>(pHandler)->Invoke(&nCode, pContext);
}
