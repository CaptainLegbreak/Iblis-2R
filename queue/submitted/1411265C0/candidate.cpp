extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_1411265C0
{
    char aData[0x28];
};
struct Lock_1411265C0
{
    Section_1411265C0* pSection;
    Lock_1411265C0(Section_1411265C0& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_1411265C0() { LeaveCriticalSection(pSection); }
};
struct Argument_1411269F0;
struct Event_1411269F0
{
    char pad00[0x28];

    void Broadcast(Argument_1411269F0& tA, Argument_1411269F0& tB, Argument_1411269F0& tC);   // 0x00000001411269F0
};
#include <string.h>
extern const char g_00000001417CECD0[];   // 0x00000001417CECD0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct MessageLite_1411265C0
{
    const void* pVtbl;                      // 0x00

    MessageLite_1411265C0(const void* p) : pVtbl(p) {}
    ~MessageLite_1411265C0() { pVtbl = g_000000014176C5F0; }
};
struct Part_1411265C0
{
    virtual void* Destroy(unsigned int nFlags);
};
struct Metadata_1411265C0
{
    void* p;

    Metadata_1411265C0() : p(nullptr) {}
    ~Metadata_1411265C0() { sub_0000000140A7CCF0(this); }
};
// An invitation to a channel, a generated protobuf message.
struct Message_00000001411AACC0 : MessageLite_1411265C0
{
    static const Message_00000001411AACC0* default_instance_;   // 0x0000000141E0F9A8

    Metadata_1411265C0 tMetadata;                   // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18  the id
    Part_1411265C0* p20;                            // 0x20
    Part_1411265C0* p28;                            // 0x28
    Part_1411265C0* p30;                            // 0x30
    Part_1411265C0* p38;                            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48

    Message_00000001411AACC0(const Message_00000001411AACC0& tFrom) : MessageLite_1411265C0(g_00000001417CECD0)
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
// Tells that an invitation to the channel is gone.
struct Object_1411265C0
{
    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    unsigned long long nId;                 // 0x30
    unsigned int nReason;                   // 0x38

    __forceinline bool HasId() const { return (nHas >> 3) & 1; }
};
struct Channel_1411265C0
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    char aUnknownB0[0xC8 - 0xB0];
    MessageVector_14110BFD0 tInvitations;   // 0xC8
    MessageVector_14110BFD0 tWatched;       // 0xE0
    char aUnknownF8[0x198 - 0xF8];
    Section_1411265C0 tSection;                     // 0x198

    bool sub_00000001411265C0(const Object_1411265C0* pMessage, Event_1411269F0* pEvent);
};

// Drops an invitation from the channel's lists and tells the listeners, with the reason.
// 0x00000001411265C0
bool Channel_1411265C0::sub_00000001411265C0(const Object_1411265C0* pMessage, Event_1411269F0* pEvent)
{
    Lock_1411265C0 tLock(tSection);
    if (!pMessage->HasId())
        return false;
    unsigned long long nId = pMessage->nId;
    Message_00000001411AACC0* p = tInvitations.Find(nId);
    if (!p)
        return false;
    Message_00000001411AACC0 tInvitation(*p);
    sub_000000014110BFD0(&tInvitations, p);
    Message_00000001411AACC0* pWatched = tWatched.Find(nId);
    if (pWatched)
        sub_000000014110BFD0(&tWatched, pWatched);
    unsigned int nReason = pMessage->nReason;
    pEvent->Broadcast((Argument_1411269F0&)tInfo, (Argument_1411269F0&)tInvitation, (Argument_1411269F0&)nReason);
    return true;
}
