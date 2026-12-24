extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_141089F50
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_141089F50
{
    Section_141089F50* pSection;
    Lock_141089F50(Section_141089F50& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141089F50() { LeaveCriticalSection(pSection); }
};

struct ChannelId_141089F50
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_141089F50
{
    static Object_141089F50* default_instance_;   // 0x0000000141D20AC0

    char aUnknown00[0x28];
    ChannelId_141089F50* pChannel;           // 0x28

    const ChannelId_141089F50& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_141089F50
{
    char aUnknown00[0x50];
};
struct Channel_141089F50
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    void Notify(const Object_141089F50* pMessage, Event_141089F50* pEvent);   // 0x00000001410A1E90
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_141089F50
{
    Channel_141089F50* p;

    Pointer_141089F50() : p(nullptr) {}
    Pointer_141089F50(const Pointer_141089F50& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_141089F50()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_141089F50 pChannel;                    // 0x30
};
struct Iterator_141087760
{
    Holder_141087E20* node;
    Holder_141087E20** bucket;
    Holder_141087E20** end;
};
struct Table_141087760;
Iterator_141087760* sub_0000000141087760(Table_141087760* self, Iterator_141087760* result, const void* key);   // 0x0000000141087760
struct Table_141087760
{
    unsigned long long bucketCount;         // 0x00
    void** buckets;                         // 0x08
    unsigned long long size;                // 0x10

    __forceinline Iterator_141087760 Find(const ChannelId_141089F50& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_141089F50
{
    char aUnknown000[0x4A0];
    Event_141089F50 tEvent;                        // 0x4A0
    char aUnknown1[0x590 - 0x4A0 - 0x50];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_141089F50 tSection;             // 0x5B0

    Pointer_141089F50 Find(const ChannelId_141089F50& tId)
    {
        Lock_141089F50 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_141089F50();
        return it.node->pChannel;
    }
};
struct Handler_141089F50
{
    void* pVtbl;                            // 0x00
    Service_141089F50* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x0000000141089F50
void sub_0000000141089F50(Handler_141089F50* pHandler, const Object_141089F50* pMessage)
{
    Service_141089F50* pService = pHandler->pService;
    Pointer_141089F50 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "-- CChannelHandler::InvitationRemoved channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &pService->tEvent);
}

