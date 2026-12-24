extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" long _InterlockedIncrement(volatile long* p);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Section_141087170
{
    char aData[0x28];
    void Enter() { EnterCriticalSection(this); }
    void Leave() { LeaveCriticalSection(this); }
};
struct Lock_141087170
{
    Section_141087170* pSection;
    Lock_141087170(Section_141087170& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141087170() { LeaveCriticalSection(pSection); }
};

struct ChannelId_141087170
{
    char aUnknown00[0x20];
    unsigned int nId;                       // 0x20
};
struct Attribute_14108A220 { char c; };
struct Attributes_1410C0C90 { char c; };
void sub_00000001410C0C90(const Attribute_14108A220* pAttribute, Attributes_1410C0C90* pAttributes);   // 0x00000001410C0C90
struct Argument_1410A22C0;
struct Event_1410A22C0
{
    char pad00[0x28];

    void Broadcast(Argument_1410A22C0& tA, Argument_1410A22C0& tB, Argument_1410A22C0& tC);   // 0x00000001410A22C0
};
struct MemberId_141087170
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_141087170& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_141087170
{
    static Member_141087170* default_instance_;     // 0x0000000141D207F8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141087170* pId;                        // 0x18
    char aUnknown20[0x48 - 0x20];           // 0x20
    Attributes_1410C0C90 tAttributes;       // 0x48
    char aUnknown49[0x68 - 0x49];

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_141087170& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_141087170
{
    Member_141087170* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_141087170* begin() const { return pData; }
    __forceinline Member_141087170* end() const { return pData + nSize; }
};
// The changed attributes of one member.
struct Change_141087170
{
    static Change_141087170* default_instance_;     // 0x0000000141D20808

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141087170* pId;                        // 0x18
    Attribute_14108A220 tAttribute;         // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_141087170& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
// Tells that the attributes of a member changed.
struct Object_141087170
{
    static Object_141087170* default_instance_;     // 0x0000000141D20A70

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x28 - 0x14];
    ChannelId_141087170* pChannel;                  // 0x28
    Change_141087170* pChange;                      // 0x30

    const ChannelId_141087170& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
    __forceinline bool HasChange() const { return (nHas >> 3) & 1; }
    __forceinline const Change_141087170& GetChange() const { return pChange ? *pChange : *default_instance_->pChange; }
};
struct Channel_141087170
{
    virtual void* Destroy(unsigned int nFlags);

    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_141087170 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_141087170 tSection;                     // 0x198

    __forceinline Member_141087170* FindMember(const MemberId_141087170& tId)
    {
        Member_141087170* p = tMembers.begin();
        for (Member_141087170* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    __forceinline void MemberAttributeChanged(const Object_141087170* pMessage, Event_1410A22C0* pEvent)
    {
        Lock_141087170 tLock(tSection);
        if (!pMessage->HasChange())
            return;
        if (!pMessage->GetChange().HasId())
            return;
        Member_141087170* pMember = FindMember(pMessage->GetChange().GetId());
        if (!pMember)
            return;
        const Change_141087170& tChange = pMessage->GetChange();
        sub_00000001410C0C90(&tChange.tAttribute, &pMember->tAttributes);
        pEvent->Broadcast((Argument_1410A22C0&)tInfo, (Argument_1410A22C0&)*pMember, (Argument_1410A22C0&)tChange.tAttribute);
    }
    void AddRef() { _InterlockedIncrement(&nRefs); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy(1);
    }
};
struct Pointer_141087170
{
    Channel_141087170* p;

    Pointer_141087170() : p(nullptr) {}
    Pointer_141087170(const Pointer_141087170& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    ~Pointer_141087170()
    {
        if (p)
            p->Release();
    }
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
    char aUnknown08[0x30 - 0x08];
    Pointer_141087170 pChannel;                    // 0x30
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

    __forceinline Iterator_141087760 Find(const ChannelId_141087170& tId)
    {
        Iterator_141087760 it;
        sub_0000000141087760(this, &it, &tId);
        return it;
    }
};

struct Service_141087170
{
    char aUnknown000[0x270];
    Event_1410A22C0 tEvent;                 // 0x270
    char aUnknown1[0x590 - 0x298];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_141087170 tSection;             // 0x5B0

    void sub_0000000141087170(const Object_141087170* pMessage);
    Pointer_141087170 Find(const ChannelId_141087170& tId)
    {
        Lock_141087170 tLock(tSection);
        Iterator_141087760 it;
        sub_0000000141087760(&tChannels, &it, &tId);
        if (!it.node)
            return Pointer_141087170();
        return it.node->pChannel;
    }
};
// 0x0000000141087170
void Service_141087170::sub_0000000141087170(const Object_141087170* pMessage)
{
    Pointer_141087170 pChannel = Find(pMessage->GetChannel());
    if (!pChannel.p)
        sub_0000000140B57020("\"bgs_client\"", 4, "<>", 0, "CChannelHandler::MemberAttributeChanged channel not found -- ", pMessage->GetChannel().nId);
    else
        pChannel.p->MemberAttributeChanged(pMessage, &tEvent);
}
