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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void MergeFrom(const Message_00000001411529D0& from);   // 0x00000001411529D0
    void Destroy() { (*(void (***)(Message_00000001411529D0*, unsigned int))this)[0](this, 0); }
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

struct Node_00000001410C1040
{
    Node_00000001410C1040* pNext;                     // 0x00
    unsigned long long nKey;                // 0x08
    Message_00000001411529D0* pMessage;               // 0x10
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

struct Map_00000001410C1040
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001410C1040** ppBuckets;                // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Node_00000001410C1040** FindLink(Node_00000001410C1040** ppBucket, unsigned long long nKey)
    {
        for (Node_00000001410C1040* pNode = *ppBucket; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppBucket = &pNode->pNext;
        return ppBucket;
    }
    __forceinline Node_00000001410C1040* Find(unsigned long long nKey)
    {
        struct View { unsigned long long nCount; Node_00000001410C1040** pp; } v = { nBuckets, ppBuckets };
        return v.pp ? *FindLink(&v.pp[(v.nCount - 1) & HashKey(nKey)], nKey) : nullptr;
    }
    __forceinline Message_00000001411529D0*& operator[](unsigned long long nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
        Node_00000001410C1040** ppBucket = &ppBuckets[HashKey(nKey) & (nBuckets - 1)];
        Node_00000001410C1040* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
                (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
            pNode = (Node_00000001410C1040*)pfnAllocate(pAllocator, sizeof(Node_00000001410C1040), 16);
            pNode->pNext = *ppBucket;
            pNode->nKey = nKey;
            pNode->pMessage = nullptr;
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
                sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets * 2);
        }
        return pNode->pMessage;
    }
    bool Add(const Message_00000001411529D0& tMessage);
};

// Keeps a copy of a message under its id, unless one is there already. Returns whether it was added.
// 0x00000001410C1040
bool Map_00000001410C1040::Add(const Message_00000001411529D0& tMessage)
{
    if (!(tMessage.has_bits[0] & 1))
        return false;
    if (Find(tMessage.f_18))
        return false;
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_00000001411529D0), 0x10);
    Message_00000001411529D0* pCopy;
    if (!pMemory)
        pCopy = nullptr;
    else
        pCopy = ::new (pMemory) Message_00000001411529D0(tMessage);
    (*this)[tMessage.f_18] = pCopy;
    return true;
}
