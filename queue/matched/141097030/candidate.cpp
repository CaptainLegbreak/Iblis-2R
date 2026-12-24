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

extern const char g_00000001416E7D88[];   // 0x00000001416E7D88

// A generated protobuf (2.x) message.
struct Message_00000001411529D0
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int has_bits[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_14132B2C0* f_20;            // 0x20
    ProtoString_14132B2C0* f_28;            // 0x28
    RepeatedField_Message f_30;             // 0x30
    unsigned long long f_48;                // 0x48
    unsigned int f_50;                      // 0x50

    Message_00000001411529D0() : pVtbl(g_00000001416E7D88)
    {
        SharedCtor();
    }
    Message_00000001411529D0(const Message_00000001411529D0& tFrom) : pVtbl(g_00000001416E7D88)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_14132B2C0* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_50 = 0;
        f_48 = 0;
        ::memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_00000001411529D0& from);   // 0x00000001411529D0
    void Destroy() { (*(void (***)(Message_00000001411529D0*, unsigned int))this)[0](this, 0); }
};

struct Vector_0000000141095700
{
    Message_00000001411529D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141095700
    void PushBack(const Message_00000001411529D0& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nSize]) Message_00000001411529D0(t);
        ++nSize;
    }
};

struct HashMap_0000000141094930;
void* sub_0000000141094930(HashMap_0000000141094930* pMap, unsigned long long nKey);   // 0x0000000141094930

struct Map_00000001410C1040
{
    bool Add(const Message_00000001411529D0& tMessage);   // 0x00000001410C1040
};

struct Iterator_141097030
{
    void* const* it;                        // 0x00

    explicit Iterator_141097030(void* const* p) : it(p) {}
    const Message_00000001411529D0& operator*() const { return *reinterpret_cast<const Message_00000001411529D0*>(*it); }
    Iterator_141097030& operator++() { ++it; return *this; }
    bool operator!=(const Iterator_141097030& tOther) const { return it != tOther.it; }
};

struct RepeatedPtrField_141097030
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08

    Iterator_141097030 begin() const { return Iterator_141097030(ppElements); }
    Iterator_141097030 end() const { return Iterator_141097030(ppElements + nCurrent); }
};

struct Info_141097030
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct List_141097030
{
    char pad00[0x20];
    RepeatedPtrField_141097030 tMessages;           // 0x20
};
struct Collector_141097030
{
    void* p00;                              // 0x00
    Info_141097030* pInfo;                          // 0x08
    List_141097030* pList;                          // 0x10
    Vector_0000000141095700* pAdded;        // 0x18
};

// The body of std::for_each.
template<typename Iterator, typename Function>
static __forceinline void ForEach_141097030(Iterator it, Iterator itEnd, Function fnEach)
{
    for (; it != itEnd; ++it)
        fnEach(*it);
}

// Files the list's messages in the map kept for the id and appends copies of the new ones to the vector.
// 0x0000000141097030
void sub_0000000141097030(Collector_141097030* pCollector, HashMap_0000000141094930* pMaps)
{
    const unsigned int nId = pCollector->pInfo->nId;
    Map_00000001410C1040* pMap = static_cast<Map_00000001410C1040*>(sub_0000000141094930(pMaps, nId));
    if (!pMap)
        return;
    const RepeatedPtrField_141097030& tMessages = pCollector->pList->tMessages;
    ForEach_141097030(tMessages.begin(), tMessages.end(), [&, pCollector](const Message_00000001411529D0& tMessage)
    {
        if (pMap->Add(tMessage))
            pCollector->pAdded->PushBack(tMessage);
    });
}
