extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_141087380
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_141087380
{
    Section_141087380* pSection;
    Lock_141087380(Section_141087380& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141087380() { LeaveCriticalSection(pSection); }
};

struct ChannelId_141087380
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Argument_14106F9F0;
struct Event_14106F9F0
{
    char pad00[0x28];

    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
// A sub-message with the channel's type flag.
struct State_141087380
{
    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    bool bWatched;                          // 0x18

    __forceinline bool HasWatched() const { return nHas & 1; }
};
// An invitation to a channel.
struct Info_14108AA90;
struct Invitation_141087380
{
    static Invitation_141087380* default_instance_;   // 0x0000000141D207E8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nId;                 // 0x18
    char aUnknown20[0x38 - 0x20];
    State_141087380* pState;                        // 0x38
    char aUnknown40[0x50 - 0x40];

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline bool HasState() const { return (nHas >> 4) & 1; }
    __forceinline const State_141087380& GetState() const { return pState ? *pState : *default_instance_->pState; }
};
struct Entries_14108AA90
{
    Invitation_141087380* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline bool Contains(unsigned long long nId) const
    {
        Invitation_141087380* p = pData;
        Invitation_141087380* pEnd = pData + nCount;
        for (; p != pEnd; ++p)
        {
            if (p->nId == nId)
                break;
        }
        return p != pEnd;
    }
};
void sub_0000000141087CD0(Entries_14108AA90* pEntries, const Info_14108AA90* pInfo);   // 0x0000000141087CD0
// Tells that somebody was invited to a channel.
struct Object_141087380
{
    static Object_141087380* default_instance_;     // 0x0000000141D20A60

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_141087380* pChannel;                  // 0x28
    Invitation_141087380* pInvitation;              // 0x30

    const ChannelId_141087380& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasInvitation() const { return (nHas >> 3) & 1; }
    __forceinline const Invitation_141087380& GetInvitation() const { return pInvitation ? *pInvitation : *default_instance_->pInvitation; }
};
struct Channel_141087380
{
    virtual void* Destroy(unsigned int nFlags);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xC8 - 0x10];                // 0x10
    Entries_14108AA90 tInvitations;         // 0xC8
    Entries_14108AA90 tWatched;             // 0xE0
    char aUnknownF8[0x198 - 0xF8];
    Section_141087380 tSection;                     // 0x198

    __forceinline void InvitationAdded(const Object_141087380* pMessage, Event_14106F9F0* pEvent)
    {
        Lock_141087380 tLock(tSection);
        if (pMessage->HasInvitation())
        {
            const Invitation_141087380& tInvitation = pMessage->GetInvitation();
            if (!tInvitation.HasId())
                return;
            unsigned long long nId = tInvitation.nId;
            if (!tInvitations.Contains(nId))
            {
                sub_0000000141087CD0(&tInvitations, (const Info_14108AA90*)&tInvitation);
                if (tInvitation.HasState() && tInvitation.GetState().HasWatched() && tInvitation.GetState().bWatched)
                    sub_0000000141087CD0(&tWatched, (const Info_14108AA90*)&tInvitation);
                pEvent->Broadcast((Argument_14106F9F0&)tInfo, (Argument_14106F9F0&)tInvitation);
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
struct Pointer_141087380
{
    Channel_141087380* p;

    Pointer_141087380() : p(nullptr) {}
    Pointer_141087380(const Pointer_141087380& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_141087380()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_141087380 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_141087380& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_141087380
{
    char aUnknown000[0x450];
    Event_14106F9F0 tEvent;                 // 0x450
    char aUnknown1[0x590 - 0x478];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_141087380 tSection;             // 0x5B0

    void sub_0000000141087380(const Object_141087380* pMessage);
    Pointer_141087380 Find(const ChannelId_141087380& tId)
    {
        Lock_141087380 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_141087380();
        return it.node->pChannel;
    }
};
// 0x0000000141087380
void Service_141087380::sub_0000000141087380(const Object_141087380* pMessage)
{
    Pointer_141087380 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::InvitationAdded channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->InvitationAdded(pMessage, &tEvent);
}
