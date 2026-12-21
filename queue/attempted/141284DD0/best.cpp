// Asks the service for a three-string reply (its two ids from this object, the request's kind and data) into a local
// message and, when the service answers, hands the reply to this object's callback; then destroys the message.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F6060[];   // 0x00000001417F6060
void sub_0000000140713320();   // 0x0000000140713320

struct Message_1412C1F50;
void sub_00000001412C1F50(Message_1412C1F50* pMessage);   // 0x00000001412C1F50

struct Message_1412C1F50
{
    Message_1412C1F50() : pVtbl(g_00000001417F6060), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        pString18 = pEmpty;
        pString20 = pEmpty;
        pString28 = pEmpty;
        aHasBits[0] = 0;
        nCachedSize = 0;
    }
    ~Message_1412C1F50() { sub_00000001412C1F50(this); }

    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pString18;       // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
    ProtoString_1413B9650* pString28;       // 0x28
};

struct Service_141284DD0;
struct ServiceVtbl_141284DD0
{
    void* aSlots[5];
    bool (*pfnRequest)(Service_141284DD0* pThis, int nFirst, int nSecond, int nKind, void* pData, Message_1412C1F50* pReply);   // slot 5
};
struct Service_141284DD0
{
    ServiceVtbl_141284DD0* pVtbl;
};
struct EventSinkHolder
{
    Service_141284DD0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141284DD0
{
    virtual void Slot0();
    virtual void Invoke(Message_1412C1F50* pReply);
};

struct Function_141284DD0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141284DD0* Get() { return bOnHeap ? (ICallable_141284DD0*)(nStorage & ~1ull) : (ICallable_141284DD0*)this; }
};

struct Request_141284DD0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141284DD0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141284DD0 tCallback;           // 0x10

    void sub_0000000141284DD0(Request_141284DD0* pRequest);
};

// 0x0000000141284DD0
void Client_141284DD0::sub_0000000141284DD0(Request_141284DD0* pRequest)
{
    Message_1412C1F50 tReply;
    Service_141284DD0* pSink = g_0000000141EBC5B8.pSink;
    if (pSink->pVtbl->pfnRequest(pSink, nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
