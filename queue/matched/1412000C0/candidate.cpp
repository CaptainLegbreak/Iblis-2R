// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, hands the reply to this object's callback with the request's target, then destroys it.
// (The shape of the verified 0x1411B60C0 with a reply that holds one sub-message.)
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

extern const char g_0000000141700D30[];   // 0x0000000141700D30

struct SubMessage_1412000C0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

// the reply type's default instance (the message type that 0x141206720 frees)
struct Deletable_0000000141206720
{
    static Deletable_0000000141206720* default_instance_;   // 0x0000000141D21160
};

// The reply message, built empty on the stack: one optional sub-message, freed unless this is the default instance.
struct Reply_1412000C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_1412000C0* pSub;             // 0x18

    Reply_1412000C0() : pVtbl(g_0000000141700D30), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pSub = nullptr;
    }
    ~Reply_1412000C0()
    {
        pVtbl = g_0000000141700D30;
        if (reinterpret_cast<const void*>(this) != Deletable_0000000141206720::default_instance_ && pSub)
            pSub->DeletingDestructor(1);
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1412000C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_1411B60C0
{
    virtual void Slot0();
    virtual void Invoke(void* pTarget, Reply_1412000C0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1411B60C0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1411B60C0* Get() { return bOnHeap ? (ICallable_1411B60C0*)(nStorage & ~1ull) : (ICallable_1411B60C0*)this; }
};

struct Target_1411B60C0
{
    char _unk0x00[0x70];
    void* pTarget;                          // 0x70
};

struct Request_1411B60C0
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    Target_1411B60C0* pTarget;              // 0x08
    char _unk0x10[8];
    void* pData;                            // 0x18
};

struct Client_1411B60C0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1411B60C0 tCallback;           // 0x10

    void sub_00000001412000C0(Request_1411B60C0* pRequest);
};

// 0x00000001412000C0
void Client_1411B60C0::sub_00000001412000C0(Request_1411B60C0* pRequest)
{
    Reply_1412000C0 tReply;
    g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply);
    void* pTarget = pRequest->pTarget->pTarget;
    tCallback.Get()->Invoke(pTarget, &tReply);
}
