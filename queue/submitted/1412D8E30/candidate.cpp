// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412D8E30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412D8E30()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412D8E30()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412D8E30
{
    const void* pVtbl;                      // 0x00
    LiteString_1412D8E30 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_1412D8E30() : pVtbl((const char*)g_000000014170DFC0)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_1412D8E30() { pVtbl = (const char*)g_000000014170DFC0; }
};
struct Reply_1412D8E30
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_1412D8E30* pMessage);
};
struct ReplyRef_1412D8E30
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_1412D8E30* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_1412D8E30*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_1412D8E30*>(const_cast<ReplyRef_1412D8E30*>(this));
    }
};
struct IProvider;
extern IProvider* CookieUpdateRequest_default_instance_;   // 0x0000000141D21468
struct Request_1412D8E30
{
    char unk0x00[0x38];
    void* pCookie;                          // 0x38
};
struct Cookies_1412D8E30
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
    virtual void Update(int nId, void* pCookie);   // +0x48
};
struct Listener_1412D8E30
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
    virtual void Changed();                 // +0x48
};
struct Service_1412D8E30
{
    char unk0x00[0x38];
    Cookies_1412D8E30* pCookies;             // 0x38
    Listener_1412D8E30 tListener;            // 0x40
};
extern int g_0000000141DCE174;   // 0x0000000141DCE174
inline void* GetCookie_1412D8E30(const Request_1412D8E30* p)
{
    return p->pCookie ? p->pCookie : reinterpret_cast<Request_1412D8E30*>(CookieUpdateRequest_default_instance_)->pCookie;
}

// Takes the cookies of the request over, answers with an empty message and tells the listener.
// 0x00000001412D8E30
void sub_00000001412D8E30(Service_1412D8E30* pService, const Request_1412D8E30* pRequest, const ReplyRef_1412D8E30& tReply)
{
    pService->pCookies->Update(g_0000000141DCE174, GetCookie_1412D8E30(pRequest));
    {
        Message_1412D8E30 tMessage;
        void* pResult = nullptr;
        tReply.Get()->Send(&pResult, &tMessage);
    }
    pService->tListener.Changed();
}
