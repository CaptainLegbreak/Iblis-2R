// Ported by tools/clone_port.py from the verified 0x00000001411B60C0 (Client_1411B60C0::Run): the same code once relocations are masked.
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, hands the reply to this object's callback with the request's target, then destroys it.
struct Element_1406B4820;
struct Array_1406B4820
{
    Element_1406B4820** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nTotal;                             // 0x10
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

extern void* g_0000000141705AA0[];   // 0x0000000141705AA0

// The reply message, built empty on the stack.
struct Reply_1411B60C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long n18;                 // 0x18
    Array_1406B4820 tItems;                 // 0x20

    Reply_1411B60C0() : pVtbl(g_0000000141705AA0), pMetadata(nullptr)
    {
        tItems.ppData = nullptr;
        tItems.nSize = 0;
        tItems.nCount = 0;
        tItems.nTotal = 0;
        aHasBits[0] = 0;
        nCachedSize = 0;
        n18 = 0;
    }
    ~Reply_1411B60C0()
    {
        pVtbl = g_0000000141705AA0;
        sub_00000001406B4820(&tItems);
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411B60C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_1411B60C0
{
    virtual void Slot0();
    virtual void Invoke(void* pTarget, Reply_1411B60C0* pReply);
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

    void sub_00000001411A4050(Request_1411B60C0* pRequest);
};

// 0x00000001411A4050
void Client_1411B60C0::sub_00000001411A4050(Request_1411B60C0* pRequest)
{
    Reply_1411B60C0 tReply;
    g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply);
    void* pTarget = pRequest->pTarget->pTarget;
    tCallback.Get()->Invoke(pTarget, &tReply);
}
