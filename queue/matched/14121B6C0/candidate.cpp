// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs this unit's own view of the types; same registers and sizes
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_00000001417D2378[];   // 0x00000001417D2378
// iblis: differs this unit's own view of the types; same registers and sizes

struct Reply_14121B6C0;
void sub_00000001411BE820(Reply_14121B6C0* pReply);   // 0x00000001411BE820
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_14121B6C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38

    Reply_14121B6C0() : pVtbl((void**)g_00000001417D2378), pMetadata(nullptr)
    {
        sub_0000000140713320();
        aHasBits[0] = 0;
        nCachedSize = 0;
        p18 = nullptr;
        pText20 = (const void*)g_0000000141DEAF58;
        pText28 = (const void*)g_0000000141DEAF58;
        pText30 = (const void*)g_0000000141DEAF58;
        n38 = 0;
    }
    ~Reply_14121B6C0() { sub_00000001411BE820(this); }
};

struct Service_14121B6C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14121B6C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14121B6C0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_14121B6C0
{
    virtual void Slot0();
    virtual void Invoke(Reply_14121B6C0* pReply);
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
    char _unk0x04[4];
    char _unk0x08[0x10];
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

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x000000014121B6C0
void Client_14121B6C0::sub_000000014121B6C0(Request_14121B6C0* pRequest)
{
    Reply_14121B6C0 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
