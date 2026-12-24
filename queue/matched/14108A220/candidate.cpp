extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_14108A220
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14108A220
{
    Section_14108A220* pSection;
    Lock_14108A220(Section_14108A220& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14108A220() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14108A220
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Argument_14106F9F0 { char c; };
struct Attribute_14108A220 { char c; };
struct Attributes_1410C0C90 { char c; };
void sub_00000001410C0C90(const Attribute_14108A220* pAttribute, Attributes_1410C0C90* pAttributes);   // 0x00000001410C0C90
struct Object_14108A220
{
    static Object_14108A220* default_instance_;   // 0x0000000141D20A78

    char aUnknown00[0x28];
    ChannelId_14108A220* pChannel;           // 0x28
    Attribute_14108A220 tAttribute;         // 0x30

    const ChannelId_14108A220& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Event_14106F9F0
{
    char aUnknown00[0x50];

    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
struct Channel_14108A220
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    char aUnknown0C[0x10 - 0x0C];
    Argument_14106F9F0 tSelf;               // 0x10
    char aUnknown11[0x110 - 0x11];
    Attributes_1410C0C90 tAttributes;       // 0x110
    char aUnknown111[0x198 - 0x111];
    Section_14108A220 tSection;             // 0x198

    void AttributeChanged(const Object_14108A220* pMessage, Event_14106F9F0* pEvent)
    {
        Lock_14108A220 tLock(tSection);
        sub_00000001410C0C90(&pMessage->tAttribute, &tAttributes);
        pEvent->Broadcast(tSelf, (Argument_14106F9F0&)pMessage->tAttribute);
    }
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14108A220
{
    Channel_14108A220* p;

    Pointer_14108A220() : p(nullptr) {}
    Pointer_14108A220(const Pointer_14108A220& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14108A220()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14108A220 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_14108A220& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_14108A220
{
    char aUnknown000[0x3B0];
    Event_14106F9F0 tEvent;                 // 0x3B0
    char aUnknown400[0x590 - 0x3B0 - 0x50];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14108A220 tSection;             // 0x5B0

    Pointer_14108A220 Find(const ChannelId_14108A220& tId)
    {
        Lock_14108A220 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14108A220();
        return it.node->pChannel;
    }
};
struct Handler_14108A220
{
    void* pVtbl;                            // 0x00
    Service_14108A220* pService;            // 0x08
};

// A message for one of the channels: hands it to the channel, or logs that there is no such channel.
// 0x000000014108A220
void sub_000000014108A220(Handler_14108A220* pHandler, const Object_14108A220* pMessage)
{
    Service_14108A220* pService = pHandler->pService;
    Pointer_14108A220 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::AttributeChanged channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->AttributeChanged(pMessage, &pService->tEvent);
}

