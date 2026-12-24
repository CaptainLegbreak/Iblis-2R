extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_1410A1E90
{
    char aData[0x28];
};
struct Lock_1410A1E90
{
    Section_1410A1E90* pSection;
    Lock_1410A1E90(Section_1410A1E90& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_1410A1E90() { LeaveCriticalSection(pSection); }
};
struct Argument_1410A22C0;
struct Event_1410A22C0
{
    char pad00[0x28];

    void Broadcast(Argument_1410A22C0& tA, Argument_1410A22C0& tB, Argument_1410A22C0& tC);   // 0x00000001410A22C0
};
#include <string.h>
extern const char g_00000001416E16D0[];   // 0x00000001416E16D0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct MessageLite_1410A1E90
{
    const void* pVtbl;                      // 0x00

    MessageLite_1410A1E90(const void* p) : pVtbl(p) {}
    ~MessageLite_1410A1E90() { pVtbl = g_000000014167F0C8; }
};
struct Part_1410A1E90
{
    virtual void* Destroy(unsigned int nFlags);
};
struct Metadata_1410A1E90
{
    void* p;

    Metadata_1410A1E90() : p(nullptr) {}
    ~Metadata_1410A1E90() { sub_0000000140A02FE0(this); }
};
// An invitation to a channel, a generated protobuf message.
struct Message_0000000141126600 : MessageLite_1410A1E90
{
    static const Message_0000000141126600* default_instance_;   // 0x0000000141D207E8

    Metadata_1410A1E90 tMetadata;                   // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18  the id
    Part_1410A1E90* p20;                            // 0x20
    Part_1410A1E90* p28;                            // 0x28
    Part_1410A1E90* p30;                            // 0x30
    Part_1410A1E90* p38;                            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48

    Message_0000000141126600(const Message_0000000141126600& tFrom) : MessageLite_1410A1E90(g_00000001416E16D0)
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
// Tells that an invitation to the channel is gone.
struct Object_1410A1E90
{
    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    unsigned long long nId;                 // 0x30
    unsigned int nReason;                   // 0x38

    __forceinline bool HasId() const { return (nHas >> 3) & 1; }
};
struct Channel_1410A1E90
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    char aUnknownB0[0xC8 - 0xB0];
    MessageVector_141087C10 tInvitations;   // 0xC8
    MessageVector_141087C10 tWatched;       // 0xE0
    char aUnknownF8[0x198 - 0xF8];
    Section_1410A1E90 tSection;                     // 0x198

    bool sub_00000001410A1E90(const Object_1410A1E90* pMessage, Event_1410A22C0* pEvent);
};

// Drops an invitation from the channel's lists and tells the listeners, with the reason.
// 0x00000001410A1E90
bool Channel_1410A1E90::sub_00000001410A1E90(const Object_1410A1E90* pMessage, Event_1410A22C0* pEvent)
{
    Lock_1410A1E90 tLock(tSection);
    if (!pMessage->HasId())
        return false;
    unsigned long long nId = pMessage->nId;
    Message_0000000141126600* p = tInvitations.Find(nId);
    if (!p)
        return false;
    Message_0000000141126600 tInvitation(*p);
    sub_0000000141087C10(&tInvitations, p);
    Message_0000000141126600* pWatched = tWatched.Find(nId);
    if (pWatched)
        sub_0000000141087C10(&tWatched, pWatched);
    unsigned int nReason = pMessage->nReason;
    pEvent->Broadcast((Argument_1410A22C0&)tInfo, (Argument_1410A22C0&)tInvitation, (Argument_1410A22C0&)nReason);
    return true;
}
