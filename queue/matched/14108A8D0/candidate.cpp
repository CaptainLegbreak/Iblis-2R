extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_14108A8D0
{
    char aData[0x28];
};
struct Lock_14108A8D0
{
    Section_14108A8D0* pSection;
    Lock_14108A8D0(Section_14108A8D0& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14108A8D0() { LeaveCriticalSection(pSection); }
};
struct Argument_14106F9F0;
struct Event_14106F9F0
{
    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
#include <string.h>
extern const char g_00000001416E16D0[];   // 0x00000001416E16D0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct MessageLite_14108A8D0
{
    const void* pVtbl;                      // 0x00

    MessageLite_14108A8D0(const void* p) : pVtbl(p) {}
    ~MessageLite_14108A8D0() { pVtbl = g_000000014167F0C8; }
};
struct Part_14108A8D0
{
    virtual void* Destroy(unsigned int nFlags);
};
struct Metadata_14108A8D0
{
    void* p;

    Metadata_14108A8D0() : p(nullptr) {}
    ~Metadata_14108A8D0() { sub_0000000140A02FE0(this); }
};
// An invitation to a channel, a generated protobuf message.
struct Message_0000000141126600 : MessageLite_14108A8D0
{
    static const Message_0000000141126600* default_instance_;   // 0x0000000141D207E8

    Metadata_14108A8D0 tMetadata;                   // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18  the id
    Part_14108A8D0* p20;                            // 0x20
    Part_14108A8D0* p28;                            // 0x28
    Part_14108A8D0* p30;                            // 0x30
    Part_14108A8D0* p38;                            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48

    Message_0000000141126600(const Message_0000000141126600& tFrom) : MessageLite_14108A8D0(g_00000001416E16D0)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Message_0000000141126600()
    {
        pVtbl = g_00000001416E16D0;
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
    void MergeFrom(const Message_0000000141126600& from);   // 0x0000000141126600
};
struct MessageVector_141087C10
{
    Message_0000000141126600* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Message_0000000141126600* end() const { return pData + nSize; }
    __forceinline Message_0000000141126600* Find(unsigned long long nId) const
    {
        Message_0000000141126600* p = pData;
        Message_0000000141126600* pEnd = pData + nSize;
        for (; p != pEnd; ++p)
        {
            if (p->f_18 == nId)
                return p;
        }
        return nullptr;
    }
};
Message_0000000141126600* sub_0000000141087C10(MessageVector_141087C10* pThis, Message_0000000141126600* pWhere);   // 0x0000000141087C10
__forceinline Message_0000000141126600* FindId(Message_0000000141126600* p, Message_0000000141126600* pEnd, unsigned long long nId)
{
    for (; p != pEnd; ++p)
        if (p->f_18 == nId)
            break;
    return p;
}
struct Object_14108A8D0
{
    char aUnknown00[0x28];
    unsigned long long nId;                 // 0x28
    unsigned int nReason;                   // 0x30
};
struct Channel_14108A8D0
{
    char aUnknown000[0x180];
    Event_14106F9F0 tRemoved;               // 0x180
    char aUnknown181[0x5D8 - 0x181];
    MessageVector_141087C10 tInvitations;   // 0x5D8
    Section_14108A8D0 tSection;             // 0x5F0
};
struct Handler_14108A8D0
{
    void* pVtbl;                            // 0x00
    Channel_14108A8D0* pChannel;            // 0x08

    void sub_000000014108A8D0(const Object_14108A8D0* pMessage);
};

// Drops an invitation from the channel's list and tells the listeners, with the reason.
// 0x000000014108A8D0
void Handler_14108A8D0::sub_000000014108A8D0(const Object_14108A8D0* pMessage)
{
    Channel_14108A8D0* pOwner = pChannel;
    Lock_14108A8D0 tLock(pOwner->tSection);
    Message_0000000141126600* pEnd = pOwner->tInvitations.end();
    unsigned long long nId = pMessage->nId;
    Message_0000000141126600* p = FindId(pOwner->tInvitations.pData, pEnd, nId);
    if (p == pEnd)
        return;
    Message_0000000141126600 tInvitation(*p);
    sub_0000000141087C10(&pOwner->tInvitations, p);
    unsigned int nReason = pMessage->nReason;
    pOwner->tRemoved.Broadcast((Argument_14106F9F0&)tInvitation, (Argument_14106F9F0&)nReason);
}
