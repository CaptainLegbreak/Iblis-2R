extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_141086F90
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_141086F90
{
    Section_141086F90* pSection;
    Lock_141086F90(Section_141086F90& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141086F90() { LeaveCriticalSection(pSection); }
};

struct ChannelId_141086F90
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
struct MemberId_141086F90
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_141086F90& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_141086F90
{
    static Member_141086F90* default_instance_;     // 0x0000000141D207F8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141086F90* pId;                        // 0x18
    char aUnknown20[0x68 - 0x20];           // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_141086F90& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_141086F90
{
    Member_141086F90* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_141086F90* begin() const { return pData; }
    __forceinline Member_141086F90* end() const { return pData + nSize; }
};
// Tells that somebody came into a channel.
struct Object_141086F90
{
    static Object_141086F90* default_instance_;     // 0x0000000141D20AA0

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_141086F90* pChannel;                  // 0x28
    Member_141086F90* pMember;                      // 0x30

    const ChannelId_141086F90& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasMember() const { return (nHas >> 3) & 1; }
    __forceinline const Member_141086F90& GetMember() const { return pMember ? *pMember : *default_instance_->pMember; }
};
struct Channel_141086F90
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void AddMember(const Member_141086F90& tMember);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_141086F90 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_141086F90 tSection;                     // 0x198

    __forceinline Member_141086F90* FindMember(const MemberId_141086F90& tId)
    {
        Member_141086F90* p = tMembers.begin();
        for (Member_141086F90* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p;
    }
    __forceinline void Notify(const Object_141086F90* pMessage, Event_14106F9F0* pEvent)
    {
        Lock_141086F90 tLock(tSection);
        if (!pMessage->HasMember())
            return;
        {
            const Member_141086F90& tMember = pMessage->GetMember();
            if (!tMember.HasId())
                return;
            if (FindMember(tMember.GetId()) != tMembers.end())
                return;
            {
                AddMember(tMember);
                pEvent->Broadcast((Argument_14106F9F0&)tInfo, (Argument_14106F9F0&)tMember);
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
struct Pointer_141086F90
{
    Channel_141086F90* p;

    Pointer_141086F90() : p(nullptr) {}
    Pointer_141086F90(const Pointer_141086F90& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_141086F90()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_141086F90 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_141086F90& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_141086F90
{
    char aUnknown000[0x1D0];
    Event_14106F9F0 tEvent;                 // 0x1D0
    char aUnknown1[0x590 - 0x1F8];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_141086F90 tSection;             // 0x5B0

    void sub_0000000141086F90(const Object_141086F90* pMessage);
    Pointer_141086F90 Find(const ChannelId_141086F90& tId)
    {
        Lock_141086F90 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_141086F90();
        return it.node->pChannel;
    }
};
// 0x0000000141086F90
void Service_141086F90::sub_0000000141086F90(const Object_141086F90* pMessage)
{
    Pointer_141086F90 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::MemberAdded channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->Notify(pMessage, &tEvent);
}
