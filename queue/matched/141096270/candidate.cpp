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

extern void* g_00000001416E7928[];   // 0x00000001416E7928

// A generated protobuf (2.x) message.
struct Message_0000000141150EB0
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_14132B2C0* f_20;            // 0x20
    unsigned int f_28;                      // 0x28
    unsigned int f_2C;                      // 0x2C
    RepeatedField_Message f_30;             // 0x30
    unsigned long long f_48;                // 0x48

    Message_0000000141150EB0() : pVtbl(g_00000001416E7928)
    {
        SharedCtor();
    }
    Message_0000000141150EB0(const Message_0000000141150EB0& tFrom) : pVtbl(g_00000001416E7928)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_14132B2C0* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_18 = 0;
        f_28 = 0;
        f_2C = 0;
        f_48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000141150EB0& from);   // 0x0000000141150EB0
    void Destroy() { (*(void (***)(Message_0000000141150EB0*, unsigned int))this)[0](this, 0); }
};

struct Vector_00000001410953E0
{
    Message_0000000141150EB0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001410953E0
    Message_0000000141150EB0* Add(const Message_0000000141150EB0& tFrom)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Message_0000000141150EB0* pNew = new (&pData[nSize]) Message_0000000141150EB0(tFrom);
        ++nSize;
        return pNew;
    }
};

struct Map_0000000141094C20
{
    bool Add(const Message_0000000141150EB0& tMessage);   // 0x0000000141094C20
};
struct Map_00000001410C1410;
void* sub_00000001410C1410(const Map_00000001410C1410* pMap, unsigned long long nKey);   // 0x00000001410C1410

struct Iterator_141096270
{
    void* const* it;                        // 0x00

    explicit Iterator_141096270(void* const* p) : it(p) {}
    const Message_0000000141150EB0& operator*() const { return *reinterpret_cast<const Message_0000000141150EB0*>(*it); }
    Iterator_141096270& operator++() { ++it; return *this; }
    bool operator!=(const Iterator_141096270& tOther) const { return it != tOther.it; }
};

struct RepeatedPtrField_141096270
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08

    Iterator_141096270 begin() const { return Iterator_141096270(ppElements); }
    Iterator_141096270 end() const { return Iterator_141096270(ppElements + nCurrent); }
};

struct Info_141096270
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct List_141096270
{
    char pad00[0x20];
    RepeatedPtrField_141096270 tMessages;           // 0x20
};
struct Collector_141096270
{
    void* p00;                              // 0x00
    Info_141096270* pInfo;                          // 0x08
    List_141096270* pList;                          // 0x10
    Vector_00000001410953E0* pAdded;        // 0x18
};

// The body of std::for_each.
template<typename Iterator, typename Function>
static __forceinline void ForEach_141096270(Iterator it, Iterator itEnd, Function fnEach)
{
    for (; it != itEnd; ++it)
        fnEach(*it);
}

// Files the list's messages in the map kept for the id and appends copies of the new ones to the vector.
// 0x0000000141096270
void sub_0000000141096270(Collector_141096270* pCollector, const Map_00000001410C1410* pMaps)
{
    Map_0000000141094C20* pMap = static_cast<Map_0000000141094C20*>(sub_00000001410C1410(pMaps, pCollector->pInfo->nId));
    if (!pMap)
        return;
    const RepeatedPtrField_141096270& tMessages = pCollector->pList->tMessages;
    ForEach_141096270(tMessages.begin(), tMessages.end(), [&](const Message_0000000141150EB0& tMessage)
    {
        if (pMap->Add(tMessage))
            pCollector->pAdded->Add(tMessage);
    });
}
