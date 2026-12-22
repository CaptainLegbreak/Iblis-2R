// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10
};

ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417D2378[];   // 0x00000001417D2378

struct Owned_1411BE820
{
    virtual void Destroy(unsigned int nFlags);
};

// The reply message, built empty on the stack.
struct Object_1411BE7C0
{
    const void* vptr;
    char aMetadata[0x10];
    Owned_1411BE820* pChild;
    ProtoString_1413B9650* p20;       // 0x20
    ProtoString_1413B9650* p28;       // 0x28
    ProtoString_1413B9650* p30;       // 0x30
    int n38;                          // 0x38

    Object_1411BE7C0()
    {
        vptr = g_00000001417D2378;
        *reinterpret_cast<void**>(aMetadata) = nullptr;
        sub_0000000140713320();
        p20 = g_0000000141DEAF58;
        p28 = g_0000000141DEAF58;
        p30 = g_0000000141DEAF58;
        *reinterpret_cast<unsigned long long*>(aMetadata + 8) = 0;
        pChild = nullptr;
        n38 = 0;
    }
    ~Object_1411BE7C0();   // 0x00000001411BE820
};

struct Service_14121B6C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Object_1411BE7C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14121B6C0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_14121B6C0
{
    virtual void Slot0();
    virtual void Invoke(Object_1411BE7C0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14121B6C0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14121B6C0* Get() { return bOnHeap ? (ICallable_14121B6C0*)(nStorage & ~1ull) : (ICallable_14121B6C0*)this; }
};

struct Request_14121B6C0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_14121B6C0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_14121B6C0 tCallback;           // 0x10

    void sub_000000014121B6C0(Request_14121B6C0* pRequest);
};

// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback. Then destroys it.
// 0x000000014121B6C0
void Client_14121B6C0::sub_000000014121B6C0(Request_14121B6C0* pRequest)
{
    Object_1411BE7C0 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
