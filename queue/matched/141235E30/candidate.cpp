// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct Owned_141235E30
{
    virtual void Destroy(unsigned int nFlags);
};

extern const char g_00000001417D9568[];   // 0x00000001417D9568
// The message type's default instance, which owns nothing.
struct Message1411F51E0;
extern Message1411F51E0* default_instance_;   // 0x0000000141E0FCA0

// The reply message, built empty on the stack.
struct Message1411F51E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_141235E30* pFirst;                // 0x18
    Owned_141235E30* pSecond;               // 0x20
    Owned_141235E30* pThird;                // 0x28
    Owned_141235E30* pFourth;               // 0x30
    unsigned long long n38;                 // 0x38
    int n40;                                // 0x40

    Message1411F51E0() : pVtbl((char*)g_00000001417D9568), pMetadata(nullptr), aHasBits(), nCachedSize(0)
    {
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        pFourth = nullptr;

        n40 = 0;
        n38 = 0;
    }
    ~Message1411F51E0()
    {
        pVtbl = (char*)g_00000001417D9568;
        if (this != default_instance_)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
            if (pThird)
                pThird->Destroy(1);
            if (pFourth)
                pFourth->Destroy(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141235E30
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Message1411F51E0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141235E30* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline Service_141235E30* GetService()
{
    return g_0000000141EBC5B8.pSink;
}

struct ICallable_141235E30
{
    virtual void Slot0();
    virtual void Invoke(Message1411F51E0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235E30
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235E30* Get() { return bOnHeap ? (ICallable_141235E30*)(nStorage & ~1ull) : (ICallable_141235E30*)this; }
};

struct Request_141235E30
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141235E30
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235E30 tCallback;           // 0x10

    void sub_0000000141235E30(Request_141235E30* pRequest);
};

// 0x0000000141235E30
void Client_141235E30::sub_0000000141235E30(Request_141235E30* pRequest)
{
    Message1411F51E0 tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
