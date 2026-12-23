
#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140C32C30
{
    ~SharedPtr_140C32C30()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    SharedPtr_140C32C30() : pObject(nullptr), pRefCount(nullptr) {}
    SharedPtr_140C32C30(SharedPtr_140C32C30&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pObject = nullptr; t.pRefCount = nullptr; }
    void Reset() { SharedPtr_140C32C30 tOld(static_cast<SharedPtr_140C32C30&&>(*this)); }
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct Target_140C342C0;
struct Record_140C34240;
void sub_0000000140C34240(Record_140C34240* pThis);   // 0x0000000140C34240
struct Source_140C342C0;
void sub_0000000140C342C0(Source_140C342C0* pSource, Target_140C342C0* pTarget);   // 0x0000000140C342C0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Stream_140C123F0;
struct ClientChatService_140C123F0
{
    void CloseStream(Stream_140C123F0* pStream);   // 0x0000000140C123F0
};
extern char g_0000000141D1E848[];   // 0x0000000141D1E848

struct Sender_140C32C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};
extern char g_0000000141A24A90;   // 0x0000000141A24A90

struct Session_140C32C30
{
    char unk0x00[8];
    int nState;                             // 0x08
    char unk0x0C[0x108 - 0x0C];
    SharedPtr_140C32C30 tShared;            // 0x108
};

// Ends the session: starts the pending timer, lets the shared object go, closes the chat stream, tells the connection in
// the way its state asks for, then resets the record.
// 0x0000000140C32C30
void sub_0000000140C32C30(Session_140C32C30* pSession, Target_140C342C0* pTarget)
{
    sub_0000000140C342C0(reinterpret_cast<Source_140C342C0*>(pSession), pTarget);
    pSession->tShared.Reset();
    reinterpret_cast<ClientChatService_140C123F0*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x50BAC0)->CloseStream(reinterpret_cast<Stream_140C123F0*>(g_0000000141D1E848));
    Sender_140C32C30* pSender = reinterpret_cast<Sender_140C32C30*>(&g_0000000141A24A90);
    if (pSession->nState == 1)
        pSender->Slot3();
    else
        pSender->Slot2();
    pSession->nState = 3;
    sub_0000000140C34240(reinterpret_cast<Record_140C34240*>(pSession));
}
