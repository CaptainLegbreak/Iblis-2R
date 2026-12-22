extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110B350
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110B350
{
    Section_14110B350* pSection;
    Lock_14110B350(Section_14110B350& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110B350() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110B350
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
struct MemberId_14110B350
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_14110B350& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_14110B350
{
    static Member_14110B350* default_instance_;     // 0x0000000141E0F9B0

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_14110B350* pId;                        // 0x18
    char aUnknown20[0x68 - 0x20];           // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_14110B350& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_14110B350
{
    Member_14110B350* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_14110B350* begin() const { return pData; }
    __forceinline Member_14110B350* end() const { return pData + nSize; }
};
// Tells that somebody came into a channel.
struct Object_14110B350
{
    static Object_14110B350* default_instance_;     // 0x0000000141E0FC98

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_14110B350* pChannel;                  // 0x28
    Member_14110B350* pMember;                      // 0x30

    const ChannelId_14110B350& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasMember() const { return (nHas >> 3) & 1; }
    __forceinline const Member_14110B350& GetMember() const { return pMember ? *pMember : *default_instance_->pMember; }
};
struct Channel_14110B350
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void AddMember(const Member_14110B350& tMember);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_14110B350 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_14110B350 tSection;                     // 0x198

    __forceinline Member_14110B350* FindMember(const MemberId_14110B350& tId)
    {
        Member_14110B350* p = tMembers.begin();
        for (Member_14110B350* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p;
    }
    __forceinline void Notify(const Object_14110B350* pMessage, Event_1410F3CD0* pEvent)
    {
        Lock_14110B350 tLock(tSection);
        if (!pMessage->HasMember())
            return;
        {
            const Member_14110B350& tMember = pMessage->GetMember();
            if (!tMember.HasId())
                return;
            if (FindMember(tMember.GetId()) != tMembers.end())
                return;
            {
                AddMember(tMember);
                pEvent->Broadcast((Argument_1410F3CD0&)tInfo, (Argument_1410F3CD0&)tMember);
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
struct Pointer_14110B350
{
    Channel_14110B350* p;

    Pointer_14110B350() : p(nullptr) {}
    Pointer_14110B350(const Pointer_14110B350& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110B350()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110B350 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110B350& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110B350
{
    char aUnknown000[0x1D0];
    Event_1410F3CD0 tEvent;                 // 0x1D0
    char aUnknown1[0x590 - 0x1F8];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110B350 tSection;             // 0x5B0

    void sub_000000014110B350(const Object_14110B350* pMessage);
    Pointer_14110B350 Find(const ChannelId_14110B350& tId)
    {
        Lock_14110B350 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110B350();
        return it.node->pChannel;
    }
};
// 0x000000014110B350
void Service_14110B350::sub_000000014110B350(const Object_14110B350* pMessage)
{
    Pointer_14110B350 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::MemberAdded channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &tEvent);
}
