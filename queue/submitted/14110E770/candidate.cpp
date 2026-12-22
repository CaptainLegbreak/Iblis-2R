extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110E770
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110E770
{
    Section_14110E770* pSection;
    Lock_14110E770(Section_14110E770& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110E770() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110E770
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_14110E770
{
    static Object_14110E770* default_instance_;   // 0x0000000141E0FCB8

    char aUnknown00[0x28];
    ChannelId_14110E770* pChannel;           // 0x28

    const ChannelId_14110E770& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_14110E770
{
    char aUnknown00[0x50];
};
struct Channel_14110E770
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    void Notify(const Object_14110E770* pMessage, Event_14110E770* pEvent);   // 0x0000000141126410
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110E770
{
    Channel_14110E770* p;

    Pointer_14110E770() : p(nullptr) {}
    Pointer_14110E770(const Pointer_14110E770& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110E770()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110E770 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110E770& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110E770
{
    char aUnknown000[0x360];
    Event_14110E770 tEvent;                        // 0x360
    char aUnknown1[0x590 - 0x360 - 0x50];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110E770 tSection;             // 0x5B0

    Pointer_14110E770 Find(const ChannelId_14110E770& tId)
    {
        Lock_14110E770 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110E770();
        return it.node->pChannel;
    }
};
struct Handler_14110E770
{
    void* pVtbl;                            // 0x00
    Service_14110E770* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x000000014110E770
void sub_000000014110E770(Handler_14110E770* pHandler, const Object_14110E770* pMessage)
{
    Service_14110E770* pService = pHandler->pService;
    Pointer_14110E770 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
    {
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::TypingIndicator channel not found -- ", pMessage->GetChannel().nId);
        return;
    }
    pChannel.p->Notify(pMessage, &pService->tEvent);
}

