#include <cstring>
#include <new>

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

extern const char g_00000001416E7E20[];   // 0x00000001416E7E20

// A generated protobuf (2.x) message.
struct Message_0000000141150170
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20
    unsigned long long f_28;                // 0x28
    unsigned long long f_30;                // 0x30
    RepeatedField_Message f_38;             // 0x38
    unsigned long long f_50;                // 0x50
    unsigned long long f_58;                // 0x58

    Message_0000000141150170(const Message_0000000141150170& tFrom) : pVtbl(g_00000001416E7E20)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_20 = 0;
        f_28 = 0;
        f_30 = 0;
        f_50 = 0;
        f_58 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000141150170& from);   // 0x0000000141150170
};

struct Vector_0000000141095570
{
    Message_0000000141150170* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141095570
    void PushBack(const Message_0000000141150170& tMessage)
    {
        unsigned long long nCap = nCapacity;
        if (nSize == nCap)
            Reserve(nCap + 1);
        new (&pData[nSize]) Message_0000000141150170(tMessage);
        ++nSize;
    }
};

struct Map_00000001410949C0
{
    bool Add(const Message_0000000141150170& tMessage);   // 0x00000001410949C0
};

struct Map_00000001410C1380;
void* sub_00000001410C1380(const Map_00000001410C1380* pMap, unsigned long long nKey);   // 0x00000001410C1380

struct Iterator_141096830
{
    void* const* it;                        // 0x00

    explicit Iterator_141096830(void* const* p) : it(p) {}
    const Message_0000000141150170& operator*() const { return *reinterpret_cast<const Message_0000000141150170*>(*it); }
    Iterator_141096830& operator++() { ++it; return *this; }
    bool operator!=(const Iterator_141096830& tOther) const { return it != tOther.it; }
};

struct RepeatedPtrField_141096830
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08

    Iterator_141096830 begin() const { return Iterator_141096830(ppElements); }
    Iterator_141096830 end() const { return Iterator_141096830(ppElements + nCurrent); }
};

struct Info_141096830
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct List_141096830
{
    char pad00[0x20];
    RepeatedPtrField_141096830 tMessages;           // 0x20
};
struct Collector_141096830
{
    void* p00;                              // 0x00
    Info_141096830* pInfo;                          // 0x08
    List_141096830* pList;                          // 0x10
    Vector_0000000141095570* pAdded;        // 0x18
};

// The body of std::for_each.
template<typename Iterator, typename Function>
static __forceinline void ForEach_141096830(Iterator it, Iterator itEnd, Function fnEach)
{
    for (; it != itEnd; ++it)
        fnEach(*it);
}

// Files the list's messages in the map kept for the id and appends copies of the new ones to the vector.
// 0x0000000141096830
void sub_0000000141096830(Collector_141096830* pCollector, const Map_00000001410C1380* pMaps)
{
    Map_00000001410949C0* pMap = static_cast<Map_00000001410949C0*>(sub_00000001410C1380(pMaps, pCollector->pInfo->nId));
    if (!pMap)
        return;
    const RepeatedPtrField_141096830& tMessages = pCollector->pList->tMessages;
    ForEach_141096830(tMessages.begin(), tMessages.end(), [&](const Message_0000000141150170& tMessage)
    {
        if (pMap->Add(tMessage))
            pCollector->pAdded->PushBack(tMessage);
    });
}
