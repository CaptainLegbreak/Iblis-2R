// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct Owned_1412314D0
{
    virtual void Destroy(unsigned int nFlags);
};

extern char g_00000001417DB530[];   // 0x00000001417DB530
// The message type's default instance, which owns nothing.
struct Message;
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141E0FDD8

// The reply message, built empty on the stack.
struct Message
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_1412314D0* pFirst;                // 0x18
    Owned_1412314D0* pSecond;               // 0x20
    unsigned long long n28;                 // 0x28
    int n30;                                // 0x30

    Message() : pVtbl(g_00000001417DB530), pMetadata(nullptr), aHasBits(), nCachedSize(0)
    {
        pFirst = nullptr;
        pSecond = nullptr;
        n28 = 0;
        n30 = 0;
    }
    ~Message()
    {
        pVtbl = g_00000001417DB530;
        if (this != ReceivedInvitationRemovedNotification_default_instance_)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_1412314D0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Message* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1412314D0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline Service_1412314D0* GetService() { return g_0000000141EBC5B8.pSink; }

struct ICallable_1412314D0
{
    virtual void Slot0();
    virtual void Invoke(Message* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1412314D0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1412314D0* Get() { return bOnHeap ? (ICallable_1412314D0*)(nStorage & ~1ull) : (ICallable_1412314D0*)this; }
};

struct Request_1412314D0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_1412314D0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1412314D0 tCallback;           // 0x10

    void sub_00000001412314D0(Request_1412314D0* pRequest);
};

// 0x00000001412314D0
void Client_1412314D0::sub_00000001412314D0(Request_1412314D0* pRequest)
{
    Message tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
