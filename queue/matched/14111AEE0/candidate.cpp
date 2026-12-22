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

extern const char g_00000001417D5408[];   // 0x00000001417D5408

// A generated protobuf (2.x) message.
struct Message_00000001411D4940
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

    Message_00000001411D4940(const Message_00000001411D4940& tFrom) : pVtbl(g_00000001417D5408)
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
    void MergeFrom(const Message_00000001411D4940& from);   // 0x00000001411D4940
};

struct Vector_0000000141119BC0
{
    Message_00000001411D4940* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141119BC0
    void PushBack(const Message_00000001411D4940& tMessage)
    {
        unsigned long long nCap = nCapacity;
        if (nSize == nCap)
            Reserve(nCap + 1);
        new (&pData[nSize]) Message_00000001411D4940(tMessage);
        ++nSize;
    }
};

struct Map_00000001411191B0
{
    bool Add(const Message_00000001411D4940& tMessage);   // 0x00000001411191B0
};

struct Map_00000001411459C0;
void* sub_00000001411459C0(const Map_00000001411459C0* pMap, unsigned long long nKey);   // 0x00000001411459C0

struct Iterator_14111AEE0
{
    void* const* it;                        // 0x00

    explicit Iterator_14111AEE0(void* const* p) : it(p) {}
    const Message_00000001411D4940& operator*() const { return *reinterpret_cast<const Message_00000001411D4940*>(*it); }
    Iterator_14111AEE0& operator++() { ++it; return *this; }
    bool operator!=(const Iterator_14111AEE0& tOther) const { return it != tOther.it; }
};

struct RepeatedPtrField_14111AEE0
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08

    Iterator_14111AEE0 begin() const { return Iterator_14111AEE0(ppElements); }
    Iterator_14111AEE0 end() const { return Iterator_14111AEE0(ppElements + nCurrent); }
};

struct Info_14111AEE0
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct List_14111AEE0
{
    char pad00[0x20];
    RepeatedPtrField_14111AEE0 tMessages;           // 0x20
};
struct Collector_14111AEE0
{
    void* p00;                              // 0x00
    Info_14111AEE0* pInfo;                          // 0x08
    List_14111AEE0* pList;                          // 0x10
    Vector_0000000141119BC0* pAdded;        // 0x18
};

// The body of std::for_each.
template<typename Iterator, typename Function>
static __forceinline void ForEach_14111AEE0(Iterator it, Iterator itEnd, Function fnEach)
{
    for (; it != itEnd; ++it)
        fnEach(*it);
}

// Files the list's messages in the map kept for the id and appends copies of the new ones to the vector.
// 0x000000014111AEE0
void sub_000000014111AEE0(Collector_14111AEE0* pCollector, const Map_00000001411459C0* pMaps)
{
    Map_00000001411191B0* pMap = static_cast<Map_00000001411191B0*>(sub_00000001411459C0(pMaps, pCollector->pInfo->nId));
    if (!pMap)
        return;
    const RepeatedPtrField_14111AEE0& tMessages = pCollector->pList->tMessages;
    ForEach_14111AEE0(tMessages.begin(), tMessages.end(), [&](const Message_00000001411D4940& tMessage)
    {
        if (pMap->Add(tMessage))
            pCollector->pAdded->PushBack(tMessage);
    });
}
