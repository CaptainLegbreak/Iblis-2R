extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_1410A1CE0
{
    char aData[0x28];
};
struct Lock_1410A1CE0
{
    Section_1410A1CE0* pSection;
    Lock_1410A1CE0(Section_1410A1CE0& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_1410A1CE0() { LeaveCriticalSection(pSection); }
};
struct MemberId_1410A1CE0
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_1410A1CE0& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
#include <new>
extern const char g_00000001416E1330[];   // 0x00000001416E1330
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A repeated scalar field: its sizes and its storage.
struct RepeatedField_1410A1CE0
{
    void* elements_;            // 0x00
    int current_size_;          // 0x08
    int total_size_;            // 0x0C
    unsigned char pad10[0x8];

    RepeatedField_1410A1CE0() : elements_(0), current_size_(0), total_size_(0) {}
};

// A repeated message field.
struct RepeatedPtrField_1410A1CE0
{
    void** elements_;           // 0x00
    int current_size_;          // 0x08
    int allocated_size_;        // 0x0C
    int total_size_;            // 0x10

    RepeatedPtrField_1410A1CE0() : elements_(0), current_size_(0), allocated_size_(0), total_size_(0) {}
};

// A generated protobuf message, 0x68 bytes (channel_types.pb.cc).
struct Message_000000014111BC80
{
    static Message_000000014111BC80* default_instance_;   // 0x0000000141D207F8

    const void* pVtbl;                          // 0x00
    void* _internal_metadata_;                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    MemberId_1410A1CE0* pId;                            // 0x18
    ProtoString_14132B2C0* f_20;                // 0x20
    ProtoString_14132B2C0* f_28;                // 0x28
    RepeatedField_1410A1CE0 f_30;               // 0x30
    RepeatedPtrField_1410A1CE0 f_48;            // 0x48
    unsigned long long f_60;                    // 0x60

    // The copy constructor: a default message, then everything merged in from the source.
    Message_000000014111BC80(const Message_000000014111BC80& from)
        : pVtbl(g_00000001416E1330), _internal_metadata_(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        pId = 0;
        f_60 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014111BC80& from);   // 0x000000014111BC80
    ~Message_000000014111BC80();   // 0x000000014111AF20
    __forceinline bool HasId() const { return _has_bits_[0] & 1; }
    __forceinline const MemberId_1410A1CE0& GetId() const { return pId ? *pId : *default_instance_->pId; }
};

struct Members_1410A1CE0
{
    Message_000000014111BC80* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Message_000000014111BC80* begin() const { return pData; }
    __forceinline Message_000000014111BC80* end() const { return pData + nSize; }
};
struct Argument_1410A2510;
struct Event_1410A2510
{
    char pad00[0x28];

    void Broadcast(Argument_1410A2510& tA, Argument_1410A2510& tB, bool bC);   // 0x00000001410A2510
};
struct Object_1410A1CE0
{
    static Object_1410A1CE0* default_instance_;     // 0x0000000141D20A68

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    MemberId_1410A1CE0* pId;                        // 0x30
    char aUnknown38[0x40 - 0x38];
    int nState;                             // 0x40

    __forceinline bool HasId() const { return (nHas >> 3) & 1; }
    __forceinline bool HasState() const { return (nHas >> 5) & 1; }
    __forceinline const MemberId_1410A1CE0& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Channel_1410A1CE0
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_1410A1CE0 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_1410A1CE0 tSection;                     // 0x198

    __forceinline Message_000000014111BC80* FindMember(const MemberId_1410A1CE0& tId)
    {
        Message_000000014111BC80* p = tMembers.begin();
        for (Message_000000014111BC80* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_00000001410A1CE0(const Object_1410A1CE0* pMessage, Event_1410A2510* pEvent);
};

// Tells the listeners that a member started or stopped typing.
// 0x00000001410A1CE0
bool Channel_1410A1CE0::sub_00000001410A1CE0(const Object_1410A1CE0* pMessage, Event_1410A2510* pEvent)
{
    Lock_1410A1CE0 tLock(tSection);
    if (!pMessage->HasId())
        return false;
    if (!pMessage->HasState())
        return false;
    Message_000000014111BC80* pMember = FindMember(pMessage->GetId());
    if (!pMember)
        return false;
    bool bTyping = pMessage->nState == 0;
    Message_000000014111BC80 tMember(*pMember);
    pEvent->Broadcast((Argument_1410A2510&)tInfo, (Argument_1410A2510&)tMember, bTyping);
    return true;
}
