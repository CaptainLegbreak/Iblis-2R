// The same shape as verified 0x14123A930 (Client_14123A930::Run), with a reply message holding one sub-message.
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, hands the reply to this object's callback with the request's target, then destroys it.

extern const char g_00000001417EE2C8[];   // 0x00000001417EE2C8
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

// The reply message, built empty on the stack: one sub-message field.
struct Reply_141284CF0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_0000000140714120* pChild;     // 0x18
    int n20;                                // 0x20

    static Reply_141284CF0* default_instance_;   // 0x0000000141E10380

    Reply_141284CF0() : pVtbl(g_00000001417EE2C8), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        n20 = 0;
        pChild = nullptr;
    }
    ~Reply_141284CF0()
    {
        pVtbl = g_00000001417EE2C8;
        if (this != default_instance_ && pChild)
            delete pChild;
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141284CF0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_14123A930
{
    virtual void Slot0();
    virtual void Invoke(void* pTarget, Reply_141284CF0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14123A930
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14123A930* Get() { return bOnHeap ? (ICallable_14123A930*)(nStorage & ~1ull) : (ICallable_14123A930*)this; }
};

struct Target_14123A930
{
    char _unk0x00[0x70];
    void* pTarget;                          // 0x70
};

struct Request_14123A930
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    Target_14123A930* pTarget;              // 0x08
    char _unk0x10[8];
    void* pData;                            // 0x18
};

struct Client_14123A930
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_14123A930 tCallback;           // 0x10

    void sub_0000000141284CF0(Request_14123A930* pRequest);
};

// 0x0000000141284CF0
void Client_14123A930::sub_0000000141284CF0(Request_14123A930* pRequest)
{
    Reply_141284CF0 tReply;
    g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply);
    void* pTarget = pRequest->pTarget->pTarget;
    tCallback.Get()->Invoke(pTarget, &tReply);
}
