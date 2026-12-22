extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110E330
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110E330
{
    Section_14110E330* pSection;
    Lock_14110E330(Section_14110E330& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110E330() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110E330
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_14110E330
{
    static Object_14110E330* default_instance_;   // 0x0000000141E0FCC0

    char aUnknown00[0x28];
    ChannelId_14110E330* pChannel;           // 0x28

    const ChannelId_14110E330& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_14110E330
{
    char aUnknown00[0x50];
};
struct Channel_14110E330
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    void Notify(const Object_14110E330* pMessage, Event_14110E330* pEvent);   // 0x00000001411265C0
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110E330
{
    Channel_14110E330* p;

    Pointer_14110E330() : p(nullptr) {}
    Pointer_14110E330(const Pointer_14110E330& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110E330()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110E330 pChannel;                    // 0x30
};
struct Iterator_14110BB20
{
    Holder_14110C1E0* node;
    Holder_14110C1E0** bucket;
    Holder_14110C1E0** end;
};
struct Table_14110BB20;
Iterator_14110BB20* sub_000000014110BB20(Table_14110BB20* self, Iterator_14110BB20* result, const void* key);   // 0x000000014110BB20
struct Table_14110BB20
{
    unsigned long long bucketCount;         // 0x00
    void** buckets;                         // 0x08
    unsigned long long size;                // 0x10

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110E330& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110E330
{
    char aUnknown000[0x4A0];
    Event_14110E330 tEvent;                        // 0x4A0
    char aUnknown1[0x590 - 0x4A0 - 0x50];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110E330 tSection;             // 0x5B0

    Pointer_14110E330 Find(const ChannelId_14110E330& tId)
    {
        Lock_14110E330 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110E330();
        return it.node->pChannel;
    }
};
struct Handler_14110E330
{
    void* pVtbl;                            // 0x00
    Service_14110E330* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x000000014110E330
void sub_000000014110E330(Handler_14110E330* pHandler, const Object_14110E330* pMessage)
{
    Service_14110E330* pService = pHandler->pService;
    Pointer_14110E330 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "-- CChannelHandler::InvitationRemoved channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &pService->tEvent);
}

