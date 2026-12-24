extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_14108A750
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14108A750
{
    Section_14108A750* pSection;
    Lock_14108A750(Section_14108A750& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14108A750() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14108A750
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_14108A750
{
    static Object_14108A750* default_instance_;   // 0x0000000141D20AB0

    char aUnknown00[0x28];
    ChannelId_14108A750* pChannel;           // 0x28

    const ChannelId_14108A750& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_14108A750
{
    char aUnknown00[0x50];
};
struct Channel_14108A750
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    void Notify(const Object_14108A750* pMessage, Event_14108A750* pEvent);   // 0x00000001410A1780
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14108A750
{
    Channel_14108A750* p;

    Pointer_14108A750() : p(nullptr) {}
    Pointer_14108A750(const Pointer_14108A750& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14108A750()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14108A750 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_14108A750& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_14108A750
{
    char aUnknown000[0x220];
    Event_14108A750 tEvent;                        // 0x220
    char aUnknown1[0x590 - 0x220 - 0x50];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14108A750 tSection;             // 0x5B0

    Pointer_14108A750 Find(const ChannelId_14108A750& tId)
    {
        Lock_14108A750 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14108A750();
        return it.node->pChannel;
    }
};
struct Handler_14108A750
{
    void* pVtbl;                            // 0x00
    Service_14108A750* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x000000014108A750
void sub_000000014108A750(Handler_14108A750* pHandler, const Object_14108A750* pMessage)
{
    Service_14108A750* pService = pHandler->pService;
    Pointer_14108A750 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::MemberRemoved channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &pService->tEvent);
}

