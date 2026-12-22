extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_14110EC90
{
    char aData[0x28];
};
struct Lock_14110EC90
{
    Section_14110EC90* pSection;
    Lock_14110EC90(Section_14110EC90& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110EC90() { LeaveCriticalSection(pSection); }
};
struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
#include <string.h>
extern const char g_00000001417CECD0[];   // 0x00000001417CECD0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct MessageLite_14110EC90
{
    const void* pVtbl;                      // 0x00

    MessageLite_14110EC90(const void* p) : pVtbl(p) {}
    ~MessageLite_14110EC90() { pVtbl = g_000000014176C5F0; }
};
struct Part_14110EC90
{
    virtual void* Destroy(unsigned int nFlags);
};
struct Metadata_14110EC90
{
    void* p;

    Metadata_14110EC90() : p(nullptr) {}
    ~Metadata_14110EC90() { sub_0000000140A7CCF0(this); }
};
// An invitation to a channel, a generated protobuf message.
struct Message_00000001411AACC0 : MessageLite_14110EC90
{
    static const Message_00000001411AACC0* default_instance_;   // 0x0000000141E0F9A8

    Metadata_14110EC90 tMetadata;                   // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18  the id
    Part_14110EC90* p20;                            // 0x20
    Part_14110EC90* p28;                            // 0x28
    Part_14110EC90* p30;                            // 0x30
    Part_14110EC90* p38;                            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48

    Message_00000001411AACC0(const Message_00000001411AACC0& tFrom) : MessageLite_14110EC90(g_00000001417CECD0)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Message_00000001411AACC0()
    {
        pVtbl = g_00000001417CECD0;
        SharedDtor();
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        n48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void SharedDtor()
    {
        if (this != default_instance_)
        {
            if (p20) p20->Destroy(1);
            if (p28) p28->Destroy(1);
            if (p30) p30->Destroy(1);
            if (p38) p38->Destroy(1);
        }
    }
    void MergeFrom(const Message_00000001411AACC0& from);   // 0x00000001411AACC0
};
struct MessageVector_14110BFD0
{
    Message_00000001411AACC0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Message_00000001411AACC0* end() const { return pData + nSize; }
    __forceinline Message_00000001411AACC0* Find(unsigned long long nId) const
    {
        Message_00000001411AACC0* p = pData;
        Message_00000001411AACC0* pEnd = pData + nSize;
        for (; p != pEnd; ++p)
        {
            if (p->f_18 == nId)
                return p;
        }
        return nullptr;
    }
};
Message_00000001411AACC0* sub_000000014110BFD0(MessageVector_14110BFD0* pThis, Message_00000001411AACC0* pWhere);   // 0x000000014110BFD0
__forceinline Message_00000001411AACC0* FindId(Message_00000001411AACC0* p, Message_00000001411AACC0* pEnd, unsigned long long nId)
{
    for (; p != pEnd; ++p)
        if (p->f_18 == nId)
            break;
    return p;
}
struct Object_14110EC90
{
    char aUnknown00[0x28];
    unsigned long long nId;                 // 0x28
    unsigned int nReason;                   // 0x30
};
struct Channel_14110EC90
{
    char aUnknown000[0x180];
    Event_1410F3CD0 tRemoved;               // 0x180
    char aUnknown181[0x5D8 - 0x181];
    MessageVector_14110BFD0 tInvitations;   // 0x5D8
    Section_14110EC90 tSection;             // 0x5F0
};
struct Handler_14110EC90
{
    void* pVtbl;                            // 0x00
    Channel_14110EC90* pChannel;            // 0x08

    void sub_000000014110EC90(const Object_14110EC90* pMessage);
};

// Drops an invitation from the channel's list and tells the listeners, with the reason.
// 0x000000014110EC90
void Handler_14110EC90::sub_000000014110EC90(const Object_14110EC90* pMessage)
{
    Channel_14110EC90* pOwner = pChannel;
    Lock_14110EC90 tLock(pOwner->tSection);
    Message_00000001411AACC0* pEnd = pOwner->tInvitations.end();
    unsigned long long nId = pMessage->nId;
    Message_00000001411AACC0* p = FindId(pOwner->tInvitations.pData, pEnd, nId);
    if (p == pEnd)
        return;
    Message_00000001411AACC0 tInvitation(*p);
    sub_000000014110BFD0(&pOwner->tInvitations, p);
    unsigned int nReason = pMessage->nReason;
    pOwner->tRemoved.Broadcast((Argument_1410F3CD0&)tInvitation, (Argument_1410F3CD0&)nReason);
}
