#include <cstring>
#include <new>

struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_14132B2C0* GetEmptyString()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141CFBD30;
}

struct UnknownFieldSet_Message
{
    void* pFields;                          // 0x00
    UnknownFieldSet_Message() : pFields(nullptr) {}
};

struct RepeatedField_Message
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10
    RepeatedField_Message() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};

extern const char g_00000001416F4300[];   // 0x00000001416F4300

// A generated protobuf (2.x) message.
struct Message_00000001411A55F0
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_14132B2C0* f_20;            // 0x20
    unsigned long long f_28;                // 0x28
    unsigned long long f_30;                // 0x30

    Message_00000001411A55F0() : pVtbl(g_00000001416F4300)
    {
        SharedCtor();
    }
    __forceinline Message_00000001411A55F0(const Message_00000001411A55F0& tFrom) : pVtbl(g_00000001416F4300)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    __forceinline void SharedCtor()
    {
        ProtoString_14132B2C0* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_18 = 0;
        f_28 = 0;
        f_30 = 0;
        f_20 = pEmpty;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001411A55F0& from);   // 0x00000001411A55F0
    void Destroy() { (*(void (***)(Message_00000001411A55F0*, unsigned int))this)[0](this, 0); }
};

struct Vector_0000000141075180
{
    Message_00000001411A55F0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141075180
    __forceinline Message_00000001411A55F0* begin() { return pData; }
    __forceinline Message_00000001411A55F0* end() { return pData + nSize; }
    __forceinline Message_00000001411A55F0* Find(const unsigned long long& nId)
    {
        Message_00000001411A55F0* pFirst = begin();
        Message_00000001411A55F0* pLast = end();
        for (; pFirst != pLast; ++pFirst)
            if (pFirst->f_18 == nId)
                break;
        return pFirst;
    }
    __forceinline bool Has(const unsigned long long& nId) { return Find(nId) != end(); }
    __forceinline void PushBack(const Message_00000001411A55F0& t)
    {
        unsigned long long nIndex = &t - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Message_00000001411A55F0* p = pData + nSize;
        if (nIndex < nSize)
            new (p) Message_00000001411A55F0(pData[nIndex]);
        else
            new (p) Message_00000001411A55F0(t);
        ++nSize;
    }
};

static __forceinline Message_00000001411A55F0* Find(Message_00000001411A55F0* p, Message_00000001411A55F0* pEnd, unsigned long long nId)
{
    for (; p != pEnd; ++p)
        if (p->f_18 == nId)
            break;
    return p;
}
struct Argument_141068270;
struct Event_141068270
{
    void Broadcast(Argument_141068270& tA);   // 0x0000000141068270
};

struct Owner_141074AA0
{
    char pad00[0x78];
    Vector_0000000141075180 tMessages;      // 0x78
    char pad90[0xB8 - 0x90];
    Event_141068270 tAdded;                 // 0xB8

    void Add(const Message_00000001411A55F0& tMessage);
};

// Adds a message unless one with the same id (+0x18) is there already, and tells the listeners.
// 0x0000000141074AA0
void Owner_141074AA0::Add(const Message_00000001411A55F0& tMessage)
{
    if (tMessages.Find(tMessage.f_18) == tMessages.end())
    {
        tMessages.PushBack(tMessage);
        tAdded.Broadcast((Argument_141068270&)tMessage);
    }
}
