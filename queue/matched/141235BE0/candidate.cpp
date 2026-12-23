// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
struct Array_140724520
{
    void* ppData;                           // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C

    Array_140724520() : ppData(nullptr), nSize(0), nCount(0) {}
};
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Owned_141235BE0
{
    virtual void Destroy(unsigned int nFlags);
};

extern void* g_00000001417DA0E0[];   // 0x00000001417DA0E0
// The message type's default instance, which owns nothing.
struct Message_1411F5DD0;
extern Message_1411F5DD0* MemberRoleChangedNotification_default_instance_;   // 0x0000000141E0FCD8

// The reply message, built empty on the stack.
struct Message_1411F5DD0
{
    void* const* pVtbl;                    // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_141235BE0* pFirst;                // 0x18
    Owned_141235BE0* pSecond;               // 0x20
    Owned_141235BE0* pThird;                // 0x28
    Array_140724520 tItems;                 // 0x30
    int n40;                                // 0x40

    Message_1411F5DD0() : pVtbl(g_00000001417DA0E0), pMetadata(nullptr)
    {
        n40 = 0;
        nCachedSize = 0; aHasBits[0] = 0;
        pThird = pSecond = pFirst = nullptr;
        
    }
    ~Message_1411F5DD0()
    {
        pVtbl = g_00000001417DA0E0;
        if (this != MemberRoleChangedNotification_default_instance_)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
            if (pThird)
                pThird->Destroy(1);
        }
        sub_0000000140724520(&tItems);
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141235BE0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Message_1411F5DD0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141235BE0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline Service_141235BE0* GetService() { return g_0000000141EBC5B8.pSink; }

struct ICallable_141235BE0
{
    virtual void Slot0();
    virtual void Invoke(Message_1411F5DD0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235BE0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235BE0* Get() { return bOnHeap ? (ICallable_141235BE0*)(nStorage & ~1ull) : (ICallable_141235BE0*)this; }
};

struct Request_141235BE0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141235BE0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235BE0 tCallback;           // 0x10

    void sub_0000000141235BE0(Request_141235BE0* pRequest);
};

// 0x0000000141235BE0
void Client_141235BE0::sub_0000000141235BE0(Request_141235BE0* pRequest)
{
    Message_1411F5DD0 tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
