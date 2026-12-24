struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141805068[];   // 0x0000000141805068
// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_140C1BF70
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_140C1BF70()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_140C1BF70()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_140C1BF70
{
    const void* pVtbl;                      // 0x00
    LiteString_140C1BF70 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_140C1BF70() : pVtbl((const char*)g_0000000141805068)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_140C1BF70() { pVtbl = (const char*)g_0000000141805068; }
};
struct Reply_140C1BF70
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_140C1BF70* pMessage);
};
struct ReplyRef_140C1BF70
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_140C1BF70* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_140C1BF70*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_140C1BF70*>(const_cast<ReplyRef_140C1BF70*>(this));
    }
};
struct Service_140C1BF70;
struct Request_140C1BF70;
void sub_0000000140C1C030(Service_140C1BF70* pService, const Request_140C1BF70* pRequest);   // 0x0000000140C1C030

// Handles the request and answers with an empty message.
// 0x0000000140C1BF70
void sub_0000000140C1BF70(Service_140C1BF70* pService, const Request_140C1BF70* pRequest, const ReplyRef_140C1BF70& tReply)
{
    sub_0000000140C1C030(pService, pRequest);
    Message_140C1BF70 tMessage;
    void* pResult = nullptr;
    tReply.Get()->Send(&pResult, &tMessage);
}
