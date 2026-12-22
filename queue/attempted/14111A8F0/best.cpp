#include <cstring>
#include <new>

struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString()
{
    sub_0000000140713320();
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

extern void* g_00000001417D4D30[];   // 0x00000001417D4D30

// A generated protobuf (2.x) message.
struct Message_00000001411D5680
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_1413B9650* f_20;            // 0x20
    unsigned int f_28;                      // 0x28
    unsigned int f_2C;                      // 0x2C
    RepeatedField_Message f_30;             // 0x30
    unsigned long long f_48;                // 0x48

    Message_00000001411D5680() : pVtbl(g_00000001417D4D30)
    {
        SharedCtor();
    }
    Message_00000001411D5680(const Message_00000001411D5680& tFrom) : pVtbl(g_00000001417D4D30)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_18 = 0;
        f_28 = 0;
        f_2C = 0;
        f_48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001411D5680& from);   // 0x00000001411D5680
    void Destroy() { (*(void (***)(Message_00000001411D5680*, unsigned int))this)[0](this, 0); }
};

struct Vector_0000000141119A30
{
    Message_00000001411D5680* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141119A30
    Message_00000001411D5680* Add(const Message_00000001411D5680& tFrom)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Message_00000001411D5680* pNew = new (&pData[nSize]) Message_00000001411D5680(tFrom);
        ++nSize;
        return pNew;
    }
};

struct Map_0000000141119410
{
    bool Add(const Message_00000001411D5680& tMessage);   // 0x0000000141119410
};
struct Map_0000000141145A50;
void* sub_0000000141145A50(const Map_0000000141145A50* pMap, unsigned long long nKey);   // 0x0000000141145A50

struct Source_14111A8F0
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct Update_14111A8F0
{
    char pad00[0x20];
    Message_00000001411D5680** ppItems;     // 0x20
    int nItems;                             // 0x28

    Message_00000001411D5680** begin() const { return ppItems; }
    Message_00000001411D5680** end() const { return ppItems + nItems; }
};
struct Collector_14111A8F0
{
    void* pVtbl;                            // 0x00
    Source_14111A8F0* pSource;              // 0x08
    Update_14111A8F0* pUpdate;              // 0x10
    Vector_0000000141119A30* pAdded;        // 0x18

    void Merge(const Map_0000000141145A50* pMaps);
};

// Adds the update's messages to the source's own map, and lists those that were new.
// 0x000000014111A8F0
void Collector_14111A8F0::Merge(const Map_0000000141145A50* pMaps)
{
    Map_0000000141119410* pMap = (Map_0000000141119410*)sub_0000000141145A50(pMaps, pSource->nId);
    if (!pMap)
        return;
    for (Message_00000001411D5680* pMessage : *pUpdate)
    {
        if (pMap->Add(*pMessage))
            pAdded->Add(*pMessage);
    }
}
