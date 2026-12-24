extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_141089DF0
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_141089DF0
{
    Section_141089DF0* pSection;
    Lock_141089DF0(Section_141089DF0& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141089DF0() { LeaveCriticalSection(pSection); }
};

struct ChannelId_141089DF0
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Inner_141089DF0
{
    static Inner_141089DF0* default_instance_;   // 0x0000000141D20778

    char aUnknown00[0x18];
    ChannelId_141089DF0* pChannel;           // 0x18

    const ChannelId_141089DF0& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Object_141089DF0
{
    static Object_141089DF0* default_instance_;   // 0x0000000141D20AA8

    char aUnknown00[0x28];
    Inner_141089DF0* pInner;                // 0x28

    const Inner_141089DF0& GetInner() const { return pInner ? *pInner : *default_instance_->pInner; }
};
struct Event_141089DF0
{
    char aUnknown00[0x50];
};
struct Channel_141089DF0
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    void Notify(const Object_141089DF0* pMessage, Event_141089DF0* pEvent);   // 0x00000001410A2080
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_141089DF0
{
    Channel_141089DF0* p;

    Pointer_141089DF0() : p(nullptr) {}
    Pointer_141089DF0(const Pointer_141089DF0& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_141089DF0()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_141089DF0 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_141089DF0& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_141089DF0
{
    char aUnknown000[0x4F0];
    Event_141089DF0 tEvent;                        // 0x4F0
    char aUnknown1[0x590 - 0x4F0 - 0x50];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_141089DF0 tSection;             // 0x5B0

    Pointer_141089DF0 Find(const ChannelId_141089DF0& tId)
    {
        Lock_141089DF0 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_141089DF0();
        return it.node->pChannel;
    }
};
struct Handler_141089DF0
{
    void* pVtbl;                            // 0x00
    Service_141089DF0* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x0000000141089DF0
void sub_0000000141089DF0(Handler_141089DF0* pHandler, const Object_141089DF0* pMessage)
{
    Service_141089DF0* pService = pHandler->pService;
    Pointer_141089DF0 pChannel = pService->Find(pMessage->GetInner().GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::SuggestionAdded channel not found -- ", pMessage->GetInner().GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &pService->tEvent);
}

