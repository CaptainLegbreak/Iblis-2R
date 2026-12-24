extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_141126410
{
    char aData[0x28];
};
struct Lock_141126410
{
    Section_141126410* pSection;
    Lock_141126410(Section_141126410& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141126410() { LeaveCriticalSection(pSection); }
};
struct MemberId_141126410
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_141126410& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
#include <new>
extern const char g_00000001417CE890[];   // 0x00000001417CE890
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A repeated scalar field: its sizes and its storage.
struct RepeatedField_141126410
{
    void* elements_;            // 0x00
    int current_size_;          // 0x08
    int total_size_;            // 0x0C
    unsigned char pad10[0x8];

    RepeatedField_141126410() : elements_(0), current_size_(0), total_size_(0) {}
};

// A repeated message field.
struct RepeatedPtrField_141126410
{
    void** elements_;           // 0x00
    int current_size_;          // 0x08
    int allocated_size_;        // 0x0C
    int total_size_;            // 0x10

    RepeatedPtrField_141126410() : elements_(0), current_size_(0), allocated_size_(0), total_size_(0) {}
};

// A generated protobuf message, 0x68 bytes (channel_types.pb.cc).
struct Message_00000001411A0340
{
    static Message_00000001411A0340* default_instance_;   // 0x0000000141E0F9B0

    const void* pVtbl;                          // 0x00
    void* _internal_metadata_;                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    MemberId_141126410* pId;                            // 0x18
    ProtoString_1413B9650* f_20;                // 0x20
    ProtoString_1413B9650* f_28;                // 0x28
    RepeatedField_141126410 f_30;               // 0x30
    RepeatedPtrField_141126410 f_48;            // 0x48
    unsigned long long f_60;                    // 0x60

    // The copy constructor: a default message, then everything merged in from the source.
    Message_00000001411A0340(const Message_00000001411A0340& from)
        : pVtbl(g_00000001417CE890), _internal_metadata_(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        pId = 0;
        f_60 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411A0340& from);   // 0x00000001411A0340
    ~Message_00000001411A0340();   // 0x000000014119F5E0
    __forceinline bool HasId() const { return _has_bits_[0] & 1; }
    __forceinline const MemberId_141126410& GetId() const { return pId ? *pId : *default_instance_->pId; }
};

struct Members_141126410
{
    Message_00000001411A0340* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Message_00000001411A0340* begin() const { return pData; }
    __forceinline Message_00000001411A0340* end() const { return pData + nSize; }
};
struct Argument_141126C40;
struct Event_141126C40
{
    char pad00[0x28];

    void Broadcast(Argument_141126C40& tA, Argument_141126C40& tB, bool bC);   // 0x0000000141126C40
};
struct Object_141126410
{
    static Object_141126410* default_instance_;     // 0x0000000141E0FCB8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    MemberId_141126410* pId;                        // 0x30
    char aUnknown38[0x40 - 0x38];
    int nState;                             // 0x40

    __forceinline bool HasId() const { return (nHas >> 3) & 1; }
    __forceinline bool HasState() const { return (nHas >> 5) & 1; }
    __forceinline const MemberId_141126410& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Channel_141126410
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_141126410 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_141126410 tSection;                     // 0x198

    __forceinline Message_00000001411A0340* FindMember(const MemberId_141126410& tId)
    {
        Message_00000001411A0340* p = tMembers.begin();
        for (Message_00000001411A0340* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_0000000141126410(const Object_141126410* pMessage, Event_141126C40* pEvent);
};

// Tells the listeners that a member started or stopped typing.
// 0x0000000141126410
bool Channel_141126410::sub_0000000141126410(const Object_141126410* pMessage, Event_141126C40* pEvent)
{
    Lock_141126410 tLock(tSection);
    if (!pMessage->HasId())
        return false;
    if (!pMessage->HasState())
        return false;
    Message_00000001411A0340* pMember = FindMember(pMessage->GetId());
    if (!pMember)
        return false;
    bool bTyping = pMessage->nState == 0;
    Message_00000001411A0340 tMember(*pMember);
    pEvent->Broadcast((Argument_141126C40&)tInfo, (Argument_141126C40&)tMember, bTyping);
    return true;
}
