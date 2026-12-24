// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0

struct Owned_14119E9F0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Element_1406B4820;
struct Array_1406B4820
{
    Element_1406B4820** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nTotal;                             // 0x10
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
extern const char g_0000000141705418[];   // 0x0000000141705418
// The message type's default instance, which owns nothing.
struct Reply_14119E9F0;
struct Deletable_0000000141229520;
extern Deletable_0000000141229520* StateChangedNotification_default_instance_;   // 0x0000000141D212A8

// The reply message, built empty on the stack.
struct Reply_14119E9F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_14119E9F0* pFirst;   // 0x18
    Array_1406B4820 tItems;   // 0x20
    int n38;   // 0x38

    Reply_14119E9F0() : pVtbl((char*)g_0000000141705418), pMetadata(nullptr)
    {
        tItems.ppData = nullptr;
        tItems.nSize = 0;
        tItems.nCount = 0;
        tItems.nTotal = 0;
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        n38 = 0;
    }
    ~Reply_14119E9F0()
    {
        pVtbl = (char*)g_0000000141705418;
        if (this != (*(Reply_14119E9F0**)&StateChangedNotification_default_instance_))
        {
            if (pFirst)
                pFirst->Destroy(1);
        }
        sub_00000001406B4820(&tItems);
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Service_14119E9F0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14119E9F0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14119E9F0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

inline Service_14119E9F0* GetService() { return g_0000000141DCD1E8.pSink; }

struct ICallable_14119E9F0
{
    virtual void Slot0();
    virtual void Invoke(Reply_14119E9F0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14119E9F0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14119E9F0* Get() { return bOnHeap ? (ICallable_14119E9F0*)(nStorage & ~1ull) : (ICallable_14119E9F0*)this; }
};

struct Request_14119E9F0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_14119E9F0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_14119E9F0 tCallback;           // 0x10

    void sub_000000014119E9F0(Request_14119E9F0* pRequest);
};

// 0x000000014119E9F0
void Client_14119E9F0::sub_000000014119E9F0(Request_14119E9F0* pRequest)
{
    Reply_14119E9F0 tReply;
    if (GetService()->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
