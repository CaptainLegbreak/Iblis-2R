extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_14108A0B0
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14108A0B0
{
    Section_14108A0B0* pSection;
    Lock_14108A0B0(Section_14108A0B0& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14108A0B0() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14108A0B0
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_14108A0B0
{
    static Object_14108A0B0* default_instance_;   // 0x0000000141D20A80

    char aUnknown00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_14108A0B0* pChannel;           // 0x28
    int nPrivacyLevel;                      // 0x30

    bool HasPrivacyLevel() const { return (nHasBits >> 3) & 1; }

    const ChannelId_14108A0B0& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Argument_1410A22C0;   // passed through to the listeners
struct Event_1410A22C0
{
    char aUnknown00[0x50];

    void Broadcast(Argument_1410A22C0& tA, Argument_1410A22C0& tB, Argument_1410A22C0& tC);   // 0x00000001410A22C0
};
struct Channel_14108A0B0
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    char aUnknown0C[0x10 - 0x0C];
    char aId[0x140 - 0x10];                 // 0x10
    int nPrivacyLevel;                      // 0x140
    char aUnknown144[0x198 - 0x144];
    Section_14108A0B0 tSection;             // 0x198

    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14108A0B0
{
    Channel_14108A0B0* p;

    Pointer_14108A0B0() : p(nullptr) {}
    Pointer_14108A0B0(const Pointer_14108A0B0& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14108A0B0()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14108A0B0 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_14108A0B0& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_14108A0B0
{
    char aUnknown000[0x400];
    Event_1410A22C0 tPrivacyChanged;        // 0x400
    char aUnknown1[0x590 - 0x400 - 0x50];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14108A0B0 tSection;             // 0x5B0

    Pointer_14108A0B0 Find(const ChannelId_14108A0B0& tId)
    {
        Lock_14108A0B0 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14108A0B0();
        return it.node->pChannel;
    }
};
struct Handler_14108A0B0
{
    void* pVtbl;                            // 0x00
    Service_14108A0B0* pService;            // 0x08
};

// The channel's privacy level changed: keeps the new one and tells the listeners the channel, the old level and the new one.
// 0x000000014108A0B0
void sub_000000014108A0B0(Handler_14108A0B0* pHandler, const Object_14108A0B0* pMessage)
{
    Service_14108A0B0* pService = pHandler->pService;
    Pointer_14108A0B0 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
    {
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::PrivacyLevelChanged channel not found -- ", pMessage->GetChannel().nId);
        return;
    }
    Lock_14108A0B0 tLock(pChannel.p->tSection);
    if (pMessage->HasPrivacyLevel())
    {
        int nOld = pChannel.p->nPrivacyLevel;
        pChannel.p->nPrivacyLevel = pMessage->nPrivacyLevel;
        pService->tPrivacyChanged.Broadcast((Argument_1410A22C0&)pChannel.p->aId, (Argument_1410A22C0&)nOld, (Argument_1410A22C0&)pChannel.p->nPrivacyLevel);
    }
}
