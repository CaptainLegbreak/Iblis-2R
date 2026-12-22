extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110E490
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110E490
{
    Section_14110E490* pSection;
    Lock_14110E490(Section_14110E490& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110E490() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110E490
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Object_14110E490
{
    static Object_14110E490* default_instance_;   // 0x0000000141E0FCC8

    char aUnknown00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_14110E490* pChannel;           // 0x28
    int nPrivacyLevel;                      // 0x30

    bool HasPrivacyLevel() const { return (nHasBits >> 3) & 1; }

    const ChannelId_14110E490& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Argument_1411269F0;   // passed through to the listeners
struct Event_1411269F0
{
    char aUnknown00[0x50];

    void Broadcast(Argument_1411269F0& tA, Argument_1411269F0& tB, Argument_1411269F0& tC);   // 0x00000001411269F0
};
struct Channel_14110E490
{
    virtual void* Destroy(unsigned int nFlags);
    volatile long nRefs;                    // 0x08

    char aUnknown0C[0x10 - 0x0C];
    char aId[0x140 - 0x10];                 // 0x10
    int nPrivacyLevel;                      // 0x140
    char aUnknown144[0x198 - 0x144];
    Section_14110E490 tSection;             // 0x198

    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110E490
{
    Channel_14110E490* p;

    Pointer_14110E490() : p(nullptr) {}
    Pointer_14110E490(const Pointer_14110E490& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110E490()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110E490 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110E490& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110E490
{
    char aUnknown000[0x400];
    Event_1411269F0 tPrivacyChanged;        // 0x400
    char aUnknown1[0x590 - 0x400 - 0x50];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110E490 tSection;             // 0x5B0

    Pointer_14110E490 Find(const ChannelId_14110E490& tId)
    {
        Lock_14110E490 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110E490();
        return it.node->pChannel;
    }
};
struct Handler_14110E490
{
    void* pVtbl;                            // 0x00
    Service_14110E490* pService;            // 0x08
};

// The channel's privacy level changed: keeps the new one and tells the listeners the channel, the old level and the new one.
// 0x000000014110E490
void sub_000000014110E490(Handler_14110E490* pHandler, const Object_14110E490* pMessage)
{
    Service_14110E490* pService = pHandler->pService;
    Pointer_14110E490 pChannel = pService->Find(pMessage->GetChannel());
    if (!pChannel.p)
    {
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::PrivacyLevelChanged channel not found -- ", pMessage->GetChannel().nId);
        return;
    }
    Lock_14110E490 tLock(pChannel.p->tSection);
    if (pMessage->HasPrivacyLevel())
    {
        int nOld = pChannel.p->nPrivacyLevel;
        pChannel.p->nPrivacyLevel = pMessage->nPrivacyLevel;
        pService->tPrivacyChanged.Broadcast((Argument_1411269F0&)pChannel.p->aId, (Argument_1411269F0&)nOld, (Argument_1411269F0&)pChannel.p->nPrivacyLevel);
    }
}
