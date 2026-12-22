extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110E600
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110E600
{
    Section_14110E600* pSection;
    Lock_14110E600(Section_14110E600& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110E600() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110E600
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Argument_1410F3CD0 { char c; };
struct Attribute_14110E600 { char c; };
struct Attributes_1411452D0 { char c; };
void sub_00000001411452D0(const Attribute_14110E600* pAttribute, Attributes_1411452D0* pAttributes);   // 0x00000001411452D0
struct Object_14110E600
{
    static Object_14110E600* default_instance_;   // 0x0000000141E0FCE8

    char aUnknown00[0x28];
    ChannelId_14110E600* pChannel;           // 0x28
    Attribute_14110E600 tAttribute;         // 0x30

    const ChannelId_14110E600& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_1410F3CD0
{
    char aUnknown00[0x50];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
struct Channel_14110E600
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    char aUnknown0C[0x10 - 0x0C];
    Argument_1410F3CD0 tSelf;               // 0x10
    char aUnknown11[0x110 - 0x11];
    Attributes_1411452D0 tAttributes;       // 0x110
    char aUnknown111[0x198 - 0x111];
    Section_14110E600 tSection;             // 0x198

    void AttributeChanged(const Object_14110E600* pMessage, Event_1410F3CD0* pEvent)
    {
        Lock_14110E600 tLock(tSection);
        sub_00000001411452D0(&pMessage->tAttribute, &tAttributes);
        pEvent->Broadcast(tSelf, (Argument_1410F3CD0&)pMessage->tAttribute);
    }
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110E600
{
    Channel_14110E600* p;

    Pointer_14110E600() : p(nullptr) {}
    Pointer_14110E600(const Pointer_14110E600& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110E600()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110E600 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110E600& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110E600
{
    char aUnknown000[0x3B0];
    Event_1410F3CD0 tEvent;                 // 0x3B0
    char aUnknown400[0x590 - 0x3B0 - 0x50];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110E600 tSection;             // 0x5B0

    Pointer_14110E600 Find(const ChannelId_14110E600& tId)
    {
        Lock_14110E600 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110E600();
        return it.node->pChannel;
    }
};
struct Handler_14110E600
{
    void* pVtbl;                            // 0x00
    Service_14110E600* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x000000014110E600
void sub_000000014110E600(Handler_14110E600* pHandler, const Object_14110E600* pMessage)
{
    Service_14110E600* pService = pHandler->pService;
    Pointer_14110E600 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::AttributeChanged channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->AttributeChanged(pMessage, &pService->tEvent);
}

