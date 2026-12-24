struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_0000000141718460[];   // 0x0000000141718460
// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_140BA12A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_140BA12A0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_140BA12A0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_140BA12A0
{
    const void* pVtbl;                      // 0x00
    LiteString_140BA12A0 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_140BA12A0() : pVtbl((const char*)g_0000000141718460)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_140BA12A0() { pVtbl = (const char*)g_0000000141718460; }
};
struct Reply_140BA12A0
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_140BA12A0* pMessage);
};
struct ReplyRef_140BA12A0
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_140BA12A0* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_140BA12A0*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_140BA12A0*>(const_cast<ReplyRef_140BA12A0*>(this));
    }
};
struct Service_140BA12A0;
struct Request_140BA12A0;
void sub_0000000140BA1360(Service_140BA12A0* pService, const Request_140BA12A0* pRequest);   // 0x0000000140BA1360

// Handles the request and answers with an empty message.
// 0x0000000140BA12A0
void sub_0000000140BA12A0(Service_140BA12A0* pService, const Request_140BA12A0* pRequest, const ReplyRef_140BA12A0& tReply)
{
    sub_0000000140BA1360(pService, pRequest);
    Message_140BA12A0 tMessage;
    void* pResult = nullptr;
    tReply.Get()->Send(&pResult, &tMessage);
}
