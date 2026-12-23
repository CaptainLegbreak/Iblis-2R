extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <cstring>
#include <new>

namespace
{
// The verified map lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
struct Value_00000001411459C0
{
    char _unk00[0x20];
    char tMember;                           // 0x20
};

struct Node_00000001411459C0
{
    Node_00000001411459C0* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_00000001411459C0* pValue;         // 0x10
};

struct Map_00000001411459C0
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001411459C0** ppBuckets;      // 0x08
};

static inline Node_00000001411459C0** FindLink_00000001411459C0(const Map_00000001411459C0* pMap, Node_00000001411459C0** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_00000001411459C0** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_00000001411459C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x00000001411459C0
__declspec(noinline) void* sub_00000001411459C0(const Map_00000001411459C0* pMap, unsigned long long nKey)
{
    Node_00000001411459C0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_00000001411459C0* pNode = *FindLink_00000001411459C0(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}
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

extern char g_00000001417D5408[];   // 0x00000001417D5408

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
    Message_00000001411D4940* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000141119BC0
};

struct NodeSet_14111B920
{
    NodeSet_14111B920* pNext;               // 0x00
    unsigned long long nKey;                // 0x08
    Message_00000001411D4940* pMessage;     // 0x10
};

struct Set_14111B920
{
    unsigned long long nBuckets;            // 0x00
    NodeSet_14111B920** ppBuckets;          // 0x08
};

struct SetIterator_14111B920
{
    NodeSet_14111B920** ppBucket;
    NodeSet_14111B920** ppEnd;
    NodeSet_14111B920* pNode;

    SetIterator_14111B920(NodeSet_14111B920** ppFirst, NodeSet_14111B920** ppLast) : ppBucket(ppFirst), ppEnd(ppLast)
    {
        pNode = *ppBucket;
        if (!pNode)
            SkipEmpty();
    }
    void SkipEmpty()
    {
        if (++ppBucket < ppEnd)
        {
            // non-original: a use that leaves no code; it makes the compiler align the first loop
            if ((int)(long long)pNode) { _ReadWriteBarrier(); }
            do
            {
                pNode = *ppBucket;
                if (pNode)
                    return;
            } while (++ppBucket < ppEnd);
        }
    }
    void Next()
    {
        NodeSet_14111B920* pNext = pNode->pNext;
        if (pNext)
        {
            pNode = pNext;
            return;
        }
        pNode = 0;
        SkipEmpty();
    }
};

struct Config_14111B920
{
    char pad0x000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

struct Context_14111B920
{
    void* pUnk00;
    Config_14111B920* pConfig;              // 0x08
    Vector_0000000141119BC0* pOut;          // 0x10
};

// Copies every message the source maps the configured id to into the output vector.
// 0x000000014111B920
void sub_000000014111B920(Context_14111B920* pThis, Map_00000001411459C0* pSource)
{
    Set_14111B920* pSet = (Set_14111B920*)sub_00000001411459C0(pSource, pThis->pConfig->nId);
    if (!pSet)
        return;
    NodeSet_14111B920** ppBucket = pSet->ppBuckets;
    if (!ppBucket)
        return;
    SetIterator_14111B920 it(ppBucket, ppBucket + pSet->nBuckets);
    for (; it.pNode; it.Next())
    {
        Vector_0000000141119BC0* pOut = pThis->pOut;
        const Message_00000001411D4940* pMessage = it.pNode->pMessage;
        if (pOut->nSize == pOut->nCapacity)
            pOut->Reserve(pOut->nCapacity + 1);
        new (&pOut->pData[pOut->nSize]) Message_00000001411D4940(*pMessage);
        ++pOut->nSize;
    }
}
