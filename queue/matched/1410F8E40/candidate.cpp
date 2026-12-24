#include <cstring>
#include <new>

struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141DEAF58;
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

extern const char g_00000001417E1810[];   // 0x00000001417E1810

// A generated protobuf (2.x) message.
struct Message_0000000141229E60
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_1413B9650* f_20;            // 0x20
    unsigned long long f_28;                // 0x28
    unsigned long long f_30;                // 0x30

    Message_0000000141229E60() : pVtbl(g_00000001417E1810)
    {
        SharedCtor();
    }
    __forceinline Message_0000000141229E60(const Message_0000000141229E60& tFrom) : pVtbl(g_00000001417E1810)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    __forceinline void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_18 = 0;
        f_28 = 0;
        f_30 = 0;
        f_20 = pEmpty;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000141229E60& from);   // 0x0000000141229E60
    void Destroy() { (*(void (***)(Message_0000000141229E60*, unsigned int))this)[0](this, 0); }
};

struct Vector_00000001410F9520
{
    Message_0000000141229E60* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001410F9520
    __forceinline Message_0000000141229E60* begin() { return pData; }
    __forceinline Message_0000000141229E60* end() { return pData + nSize; }
    __forceinline Message_0000000141229E60* Find(const unsigned long long& nId)
    {
        Message_0000000141229E60* pFirst = begin();
        Message_0000000141229E60* pLast = end();
        for (; pFirst != pLast; ++pFirst)
            if (pFirst->f_18 == nId)
                break;
        return pFirst;
    }
    __forceinline bool Has(const unsigned long long& nId) { return Find(nId) != end(); }
    __forceinline void PushBack(const Message_0000000141229E60& t)
    {
        unsigned long long nIndex = &t - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Message_0000000141229E60* p = pData + nSize;
        if (nIndex < nSize)
            new (p) Message_0000000141229E60(pData[nIndex]);
        else
            new (p) Message_0000000141229E60(t);
        ++nSize;
    }
};

static __forceinline Message_0000000141229E60* Find(Message_0000000141229E60* p, Message_0000000141229E60* pEnd, unsigned long long nId)
{
    for (; p != pEnd; ++p)
        if (p->f_18 == nId)
            break;
    return p;
}
struct Argument_1410EC550;
struct Event_1410EC550
{
    void Broadcast(Argument_1410EC550& tA);   // 0x00000001410EC550
};

struct Owner_1410F8E40
{
    char pad00[0x78];
    Vector_00000001410F9520 tMessages;      // 0x78
    char pad90[0xB8 - 0x90];
    Event_1410EC550 tAdded;                 // 0xB8

    void Add(const Message_0000000141229E60& tMessage);
};

// Adds a message unless one with the same id (+0x18) is there already, and tells the listeners.
// 0x00000001410F8E40
void Owner_1410F8E40::Add(const Message_0000000141229E60& tMessage)
{
    if (tMessages.Find(tMessage.f_18) == tMessages.end())
    {
        tMessages.PushBack(tMessage);
        tAdded.Broadcast((Argument_1410EC550&)tMessage);
    }
}
