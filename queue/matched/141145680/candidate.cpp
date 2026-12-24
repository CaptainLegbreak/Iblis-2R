#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

extern const char g_00000001417D5240[];   // 0x00000001417D5240

// A generated protobuf (2.x) message.
struct Message_00000001411D7210
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int has_bits[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_1413B9650* f_20;            // 0x20
    ProtoString_1413B9650* f_28;            // 0x28
    RepeatedField_Message f_30;             // 0x30
    unsigned long long f_48;                // 0x48
    unsigned int f_50;                      // 0x50

    Message_00000001411D7210() : pVtbl(g_00000001417D5240)
    {
        SharedCtor();
    }
    Message_00000001411D7210(const Message_00000001411D7210& tFrom) : pVtbl(g_00000001417D5240)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_50 = 0;
        f_48 = 0;
        ::memset(has_bits, 0, sizeof(has_bits));
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void MergeFrom(const Message_00000001411D7210& from);   // 0x00000001411D7210
    void Destroy() { (*(void (***)(Message_00000001411D7210*, unsigned int))this)[0](this, 0); }
};

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Node_0000000141145680
{
    Node_0000000141145680* pNext;                     // 0x00
    unsigned long long nKey;                // 0x08
    Message_00000001411D7210* pMessage;               // 0x10
};

static __forceinline unsigned long long HashKey(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_0000000141145680
{
    unsigned long long nBuckets;            // 0x00
    Node_0000000141145680** ppBuckets;                // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Node_0000000141145680** FindLink(Node_0000000141145680** ppBucket, unsigned long long nKey)
    {
        for (Node_0000000141145680* pNode = *ppBucket; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppBucket = &pNode->pNext;
        return ppBucket;
    }
    __forceinline Node_0000000141145680* Find(unsigned long long nKey)
    {
        struct View { unsigned long long nCount; Node_0000000141145680** pp; } v = { nBuckets, ppBuckets };
        return v.pp ? *FindLink(&v.pp[(v.nCount - 1) & HashKey(nKey)], nKey) : nullptr;
    }
    __forceinline Message_00000001411D7210*& operator[](unsigned long long nKey)
    {
        if (!ppBuckets)
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets);
        Node_0000000141145680** ppBucket = &ppBuckets[HashKey(nKey) & (nBuckets - 1)];
        Node_0000000141145680* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
                (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
            pNode = (Node_0000000141145680*)pfnAllocate(pAllocator, sizeof(Node_0000000141145680), 16);
            pNode->pNext = *ppBucket;
            pNode->nKey = nKey;
            pNode->pMessage = nullptr;
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
                sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets * 2);
        }
        return pNode->pMessage;
    }
    bool Add(const Message_00000001411D7210& tMessage);
};

// Keeps a copy of a message under its id, unless one is there already. Returns whether it was added.
// 0x0000000141145680
bool Map_0000000141145680::Add(const Message_00000001411D7210& tMessage)
{
    if (!(tMessage.has_bits[0] & 1))
        return false;
    if (Find(tMessage.f_18))
        return false;
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_00000001411D7210), 0x10);
    Message_00000001411D7210* pCopy;
    if (!pMemory)
        pCopy = nullptr;
    else
        pCopy = ::new (pMemory) Message_00000001411D7210(tMessage);
    (*this)[tMessage.f_18] = pCopy;
    return true;
}
