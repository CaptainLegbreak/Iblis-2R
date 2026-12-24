
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140BB7CC0
{
    ~SharedPtr_140BB7CC0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    SharedPtr_140BB7CC0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedPtr_140BB7CC0(SharedPtr_140BB7CC0&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pObject = nullptr; t.pRefCount = nullptr; }
    void Reset() { SharedPtr_140BB7CC0 tOld(static_cast<SharedPtr_140BB7CC0&&>(*this)); }
    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct Target_140BB92B0;
struct Record_140BB9230;
void sub_0000000140BB9230(Record_140BB9230* pThis);   // 0x0000000140BB9230
struct Source_140BB92B0;
void sub_0000000140BB92B0(Source_140BB92B0* pSource, Target_140BB92B0* pTarget);   // 0x0000000140BB92B0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Stream_140B97730;
struct ClientChatService_140B97730
{
    void CloseStream(Stream_140B97730* pStream);   // 0x0000000140B97730
};
extern Stream_140B97730 g_0000000141C2F670;   // 0x0000000141C2F670

struct Sender_140BB7CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};
extern char g_0000000141935890;   // 0x0000000141935890

struct Session_140BB7CC0
{
    char unk0x00[8];
    int nState;                             // 0x08
    char unk0x0C[0x108 - 0x0C];
    SharedPtr_140BB7CC0 tShared;            // 0x108
};

// Ends the session: starts the pending timer, lets the shared object go, closes the chat stream, tells the connection in
// the way its state asks for, then resets the record.
// 0x0000000140BB7CC0
void sub_0000000140BB7CC0(Session_140BB7CC0* pSession, Target_140BB92B0* pTarget)
{
    sub_0000000140BB92B0(reinterpret_cast<Source_140BB92B0*>(pSession), pTarget);
    pSession->tShared.Reset();
    reinterpret_cast<ClientChatService_140B97730*>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x50BAC0)->CloseStream(&g_0000000141C2F670);
    Sender_140BB7CC0* pSender = reinterpret_cast<Sender_140BB7CC0*>(&g_0000000141935890);
    if (pSession->nState == 1)
        pSender->Slot3();
    else
        pSender->Slot2();
    pSession->nState = 3;
    sub_0000000140BB9230(reinterpret_cast<Record_140BB9230*>(pSession));
}
