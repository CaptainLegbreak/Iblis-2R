// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0

struct Owned_1411B16F0
{
    virtual void Destroy(unsigned int nFlags);
};

extern const char g_00000001416EBDB0[];   // 0x00000001416EBDB0
// The message type's default instance, which owns nothing.
struct Message_141D20AA0;
extern Message_141D20AA0* default_instance_;   // 0x0000000141D20AA0

// The reply message, built empty on the stack.
struct Message_141D20AA0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_1411B16F0* pFirst;                // 0x18
    Owned_1411B16F0* pSecond;               // 0x20
    Owned_1411B16F0* pThird;                // 0x28
    Owned_1411B16F0* pFourth;               // 0x30

    Message_141D20AA0() : pVtbl((char*)g_00000001416EBDB0), pMetadata(nullptr), aHasBits(), nCachedSize(0)
    {
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        pFourth = nullptr;
    }
    ~Message_141D20AA0()
    {
        pVtbl = (char*)g_00000001416EBDB0;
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
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Service_1411B16F0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Message_141D20AA0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B16F0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

inline Service_1411B16F0* GetService() { return g_0000000141DCD1E8.pSink; }

struct ICallable_1411B16F0
{
    virtual void Slot0();
    virtual void Invoke(Message_141D20AA0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1411B16F0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1411B16F0* Get() { return bOnHeap ? (ICallable_1411B16F0*)(nStorage & ~1ull) : (ICallable_1411B16F0*)this; }
};

struct Request_1411B16F0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_1411B16F0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1411B16F0 tCallback;           // 0x10

    void sub_00000001411B16F0(Request_1411B16F0* pRequest);
};

// 0x00000001411B16F0
void Client_1411B16F0::sub_00000001411B16F0(Request_1411B16F0* pRequest)
{
    Message_141D20AA0 tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
