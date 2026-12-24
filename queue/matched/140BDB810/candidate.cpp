struct sub_0000000140BDB810_Handler
{
    virtual void Unknown00() = 0;
    virtual void Invoke(const int* pCode, void* pContext) = 0;
};

union sub_0000000140BDB810_HandlerSlot
{
    unsigned char nLow;
    unsigned long long nTagged;   // bit 0 set: a heap handler; clear: the handler is stored here
};

struct Name_0000000140BDB5F0
{
    unsigned char aUnknown00[0x28];
    sub_0000000140BDB810_HandlerSlot handler;
};

struct Request_0000000140BDB5F0
{
    unsigned char aUnknown00[8];
    Name_0000000140BDB5F0 context;
};

void sub_0000000140C05D60(Request_0000000140BDB5F0* pRequest, const char* pFormat, int nStatus, Name_0000000140BDB5F0* pName);   // 0x0000000140C05D60

// 0x0000000140BDB810
void sub_0000000140BDB810(Request_0000000140BDB5F0* pRequest, const int* pCode)
{
    int nCode = *pCode;
    Name_0000000140BDB5F0* pContext = &pRequest->context;
    sub_0000000140C05D60(pRequest, "Failed to reject invite from %s", nCode, pContext);
    void* pHandler = &pContext->handler;
    if ((pContext->handler.nLow & 1) != 0)
    {
        pHandler = reinterpret_cast<void*>(*static_cast<unsigned long long*>(pHandler) & ~1ULL);
    }
    static_cast<sub_0000000140BDB810_Handler*>(pHandler)->Invoke(&nCode, pContext);
}
