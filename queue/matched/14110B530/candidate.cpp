extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Section_14110B530
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_14110B530
{
    Section_14110B530* pSection;
    Lock_14110B530(Section_14110B530& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110B530() { LeaveCriticalSection(pSection); }
};

struct ChannelId_14110B530
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Attribute_14110E600 { char c; };
struct Attributes_1411452D0 { char c; };
void sub_00000001411452D0(const Attribute_14110E600* pAttribute, Attributes_1411452D0* pAttributes);   // 0x00000001411452D0
struct Argument_1411269F0;
struct Event_1411269F0
{
    char pad00[0x28];

    void Broadcast(Argument_1411269F0& tA, Argument_1411269F0& tB, Argument_1411269F0& tC);   // 0x00000001411269F0
};
struct MemberId_14110B530
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_14110B530& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_14110B530
{
    static Member_14110B530* default_instance_;     // 0x0000000141E0F9B0

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_14110B530* pId;                        // 0x18
    char aUnknown20[0x48 - 0x20];           // 0x20
    Attributes_1411452D0 tAttributes;       // 0x48
    char aUnknown49[0x68 - 0x49];

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_14110B530& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_14110B530
{
    Member_14110B530* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_14110B530* begin() const { return pData; }
    __forceinline Member_14110B530* end() const { return pData + nSize; }
};
// The changed attributes of one member.
struct Change_14110B530
{
    static Change_14110B530* default_instance_;     // 0x0000000141E0F9D8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_14110B530* pId;                        // 0x18
    Attribute_14110E600 tAttribute;         // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_14110B530& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
// Tells that the attributes of a member changed.
struct Object_14110B530
{
    static Object_14110B530* default_instance_;     // 0x0000000141E0FC88

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_14110B530* pChannel;                  // 0x28
    Change_14110B530* pChange;                      // 0x30

    const ChannelId_14110B530& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasChange() const { return (nHas >> 3) & 1; }
    __forceinline const Change_14110B530& GetChange() const { return pChange ? *pChange : *default_instance_->pChange; }
};
struct Channel_14110B530
{
    virtual void* Destroy(unsigned int nFlags);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_14110B530 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_14110B530 tSection;                     // 0x198

    __forceinline Member_14110B530* FindMember(const MemberId_14110B530& tId)
    {
        Member_14110B530* p = tMembers.begin();
        for (Member_14110B530* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    __forceinline void MemberAttributeChanged(const Object_14110B530* pMessage, Event_1411269F0* pEvent)
    {
        Lock_14110B530 tLock(tSection);
        if (!pMessage->HasChange())
            return;
        if (!pMessage->GetChange().HasId())
            return;
        Member_14110B530* pMember = FindMember(pMessage->GetChange().GetId());
        if (!pMember)
            return;
        const Change_14110B530& tChange = pMessage->GetChange();
        sub_00000001411452D0(&tChange.tAttribute, &pMember->tAttributes);
        pEvent->Broadcast((Argument_1411269F0&)tInfo, (Argument_1411269F0&)*pMember, (Argument_1411269F0&)tChange.tAttribute);
    }
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_14110B530
{
    Channel_14110B530* p;

    Pointer_14110B530() : p(nullptr) {}
    Pointer_14110B530(const Pointer_14110B530& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_14110B530()
    {
        if (p)
            p->Release();
    }
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_14110B530 pChannel;                    // 0x30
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

    __forceinline Iterator_14110BB20 Find(const ChannelId_14110B530& tId)
    {
        Iterator_14110BB20 it;
        sub_000000014110BB20(this, &it, &tId);
        return it;
    }
};

struct Service_14110B530
{
    char aUnknown000[0x270];
    Event_1411269F0 tEvent;                 // 0x270
    char aUnknown1[0x590 - 0x298];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110B530 tSection;             // 0x5B0

    void sub_000000014110B530(const Object_14110B530* pMessage);
    Pointer_14110B530 Find(const ChannelId_14110B530& tId)
    {
        Lock_14110B530 tLock(tSection);
        Iterator_14110BB20 it;
        sub_000000014110BB20(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_14110B530();
        return it.node->pChannel;
    }
};
// 0x000000014110B530
void Service_14110B530::sub_000000014110B530(const Object_14110B530* pMessage)
{
    Pointer_14110B530 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140BD1C10("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::MemberAttributeChanged channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->MemberAttributeChanged(pMessage, &tEvent);
}
