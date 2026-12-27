// iblis: std:c++17
#include <intrin.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// What the map keeps; it goes through its virtual destructor.
struct Object_140B8B4E0
{
    virtual ~Object_140B8B4E0();
};
struct Node_140B8B4E0
{
    Node_140B8B4E0* pNext;                  // 0x00
    long long nKey;                         // 0x08
    Object_140B8B4E0* pObject;              // 0x10
};
struct BlzHashTable;
void sub_141288580(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000141288580
bool sub_0000000141288500();   // 0x0000000141288500
struct HashMap_140B8B4E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140B8B4E0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};
extern HashMap_140B8B4E0 g_0000000141C38278;   // 0x0000000141C38278
// iblis: differs the number at this address is the first member of the map, which this unit uses as a whole

__forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
__forceinline Node_140B8B4E0** FindLink(Node_140B8B4E0** ppLink, long long nKey)
{
    for (Node_140B8B4E0* p = *ppLink; p; p = p->pNext)
    {
        if (nKey == p->nKey)
            break;
        ppLink = &p->pNext;
    }
    return ppLink;
}

// Takes the object that belongs to a key out of the map and deletes it.
// 0x0000000140B8B350
void sub_0000000140B8B350(const long long* pKey)
{
    const long long nKey = *pKey;
    _ReadBarrier();   // non-original: a barrier without code, so that the compiler saves its registers before it reads the count
    if (g_0000000141DCE268)
        GetCurrentThreadId();
    if (!g_0000000141C38278.ppBuckets)
        sub_141288580(nullptr, g_0000000141C38278.nBucketCount);
    const unsigned long long nHash = HashKey(nKey);
    Node_140B8B4E0** ppBucket = &g_0000000141C38278.ppBuckets[nHash & (g_0000000141C38278.nBucketCount - 1)];
    Node_140B8B4E0* pNode = *FindLink(ppBucket, nKey);
    if (!pNode)
    {
        IAllocator_415AEB00& tAllocator = *sub_0000000140B3AC60(); pNode = (Node_140B8B4E0*)tAllocator.Allocate(sizeof(Node_140B8B4E0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        pNode->pObject = nullptr;
        *ppBucket = pNode;
        ++g_0000000141C38278.nSize;
        sub_0000000141288500();
    }
    Object_140B8B4E0* pObject = pNode->pObject;
    if (g_0000000141C38278.ppBuckets)
    {
        Node_140B8B4E0** ppLink = FindLink(&g_0000000141C38278.ppBuckets[nHash & (g_0000000141C38278.nBucketCount - 1)], nKey);
        Node_140B8B4E0* pOld = *ppLink;
        if (pOld)
        {
            Node_140B8B4E0* pNext = pOld->pNext;
            sub_0000000140B3AC60()->Free(pOld);
            *ppLink = pNext;
            --g_0000000141C38278.nSize;
        }
    }
    delete pObject;
}
