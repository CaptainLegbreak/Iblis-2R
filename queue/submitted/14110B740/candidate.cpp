extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110B740
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110B740
{
    Section_14110B740* pSection;
    Lock_14110B740(Section_14110B740& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110B740() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110B740
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    char pad00[0x28];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
// A sub-message with the channel's type flag.
struct State_14110B740
{
    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    bool bWatched;                          // 0x18

    __forceinline bool HasWatched() const { return nHas & 1; }
};
// An invitation to a channel.
struct Info_14110EE50;
struct Invitation_14110B740
{
    static Invitation_14110B740* default_instance_;   // 0x0000000141E0F9A8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nId;                 // 0x18
    char aUnknown20[0x38 - 0x20];
    State_14110B740* pState;                        // 0x38
    char aUnknown40[0x50 - 0x40];

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline bool HasState() const { return (nHas >> 4) & 1; }
    __forceinline const State_14110B740& GetState() const { return pState ? *pState : *default_instance_->pState; }
};
struct Entries_14110EE50
{
    Invitation_14110B740* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline bool Contains(unsigned long long nId) const
    {
        Invitation_14110B740* p = pData;
        Invitation_14110B740* pEnd = pData + nCount;
        for (; p != pEnd; ++p)
        {
            if (p->nId == nId)
                break;
        }
        return p != pEnd;
    }
};
void sub_000000014110C090(Entries_14110EE50* pEntries, const Info_14110EE50* pInfo);   // 0x000000014110C090
// Tells that somebody was invited to a channel.
struct Object_14110B740
{
    static Object_14110B740* default_instance_;     // 0x0000000141E0FC90

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_14110B740* pChannel;                  // 0x28
    Invitation_14110B740* pInvitation;              // 0x30

    const ChannelId_14110B740& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasInvitation() const { return (nHas >> 3) & 1; }
    __forceinline const Invitation_14110B740& GetInvitation() const { return pInvitation ? *pInvitation : *default_instance_->pInvitation; }
};
struct Channel_14110B740
{
    virtual void* Destroy(unsigned int nFlags);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xC8 - 0x10];                // 0x10
    Entries_14110EE50 tInvitations;         // 0xC8
    Entries_14110EE50 tWatched;             // 0xE0
    char aUnknownF8[0x198 - 0xF8];
    Section_14110B740 tSection;                     // 0x198

    __forceinline void InvitationAdded(const Object_14110B740* pMessage, Event_1410F3CD0* pEvent)
    {
        Lock_14110B740 tLock(tSection);
        if (pMessage->HasInvitation())
        {
            const Invitation_14110B740& tInvitation = pMessage->GetInvitation();
            if (!tInvitation.HasId())
                return;
            unsigned long long nId = tInvitation.nId;
            if (!tInvitations.Contains(nId))
            {
                sub_000000014110C090(&tInvitations, (const Info_14110EE50*)&tInvitation);
                if (tInvitation.HasState() && tInvitation.GetState().HasWatched() && tInvitation.GetState().bWatched)
                    sub_000000014110C090(&tWatched, (const Info_14110EE50*)&tInvitation);
                pEvent->Broadcast((Argument_1410F3CD0&)tInfo, (Argument_1410F3CD0&)tInvitation);
            }
        }
    }
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110B740
{
    Channel_14110B740* p;

    Pointer_14110B740() : p(nullptr) {}
    Pointer_14110B740(const Pointer_14110B740& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110B740()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110B740 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110B740& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110B740
{
    char aUnknown000[0x450];
    Event_1410F3CD0 tEvent;                 // 0x450
    char aUnknown1[0x590 - 0x478];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110B740 tSection;             // 0x5B0

    void sub_000000014110B740(const Object_14110B740* pMessage);
    Pointer_14110B740 Find(const ChannelId_14110B740& tId)
    {
        Lock_14110B740 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110B740();
        return it.node->pChannel;
    }
};
// 0x000000014110B740
void Service_14110B740::sub_000000014110B740(const Object_14110B740* pMessage)
{
    Pointer_14110B740 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::InvitationAdded channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->InvitationAdded(pMessage, &tEvent);
}
