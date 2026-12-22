// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

extern char g_00000001417D4430[];   // 0x00000001417D4430

// The reply message, built empty on the stack.
struct Reply_141284880
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nA;   // 0x18
    unsigned long long nB;   // 0x20
    int nC;   // 0x28

    Reply_141284880() : pVtbl(g_00000001417D4430), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        nC = 0;
        nA = 0;
        nB = 0;
    }
    ~Reply_141284880()
    {
        pVtbl = g_00000001417D4430;
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141284880
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141284880* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141284880* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline Service_141284880* GetService() { return g_0000000141EBC5B8.pSink; }

struct ICallable_141284880
{
    virtual void Slot0();
    virtual void Invoke(Reply_141284880* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141284880
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141284880* Get() { return bOnHeap ? (ICallable_141284880*)(nStorage & ~1ull) : (ICallable_141284880*)this; }
};

struct Request_141284880
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141284880
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141284880 tCallback;           // 0x10

    void sub_0000000141284880(Request_141284880* pRequest);
};

// 0x0000000141284880
void Client_141284880::sub_0000000141284880(Request_141284880* pRequest)
{
    Reply_141284880 tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
