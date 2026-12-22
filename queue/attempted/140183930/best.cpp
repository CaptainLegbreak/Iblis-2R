// Sets a 4-byte value in a registry of typed buffers keyed by a fixed type hash (0x838E27F92C679132): makes the
// entry (an empty buffer flagged new) on first use, then clears the flag and copies the 4 bytes in.
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780
extern char g_0000000141A87F18[]; // 0x0000000141A87F18

inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Object_1400F9010
{
    void* p0;                                   // 0x00
    void* p8;                                   // 0x08
    void* pBuffer;                              // 0x10
    bool bNew;                                  // 0x18
};
struct Owned_1400F9010
{
    Object_1400F9010* p;

    explicit Owned_1400F9010(Object_1400F9010* pObject) : p(pObject) {}
    __forceinline ~Owned_1400F9010()
    {
        Object_1400F9010* pObject = p;
        if (pObject)
        {
            if (pObject->pBuffer)
                reinterpret_cast<IAllocator_415AEB00*>(g_0000000141A87F18)->Free(pObject->pBuffer);
            GetAllocator()->Free(pObject);
        }
    }
};
struct Node_1400F9010
{
    Node_1400F9010* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Owned_1400F9010 tValue;                     // 0x10
};
struct Iterator_1400F9010
{
    Node_1400F9010* pNode;                      // 0x00
    Node_1400F9010** ppBucket;                  // 0x08
    Node_1400F9010** ppEnd;                     // 0x10
};
struct InsertResult_1400F9010
{
    Iterator_1400F9010 it;                      // 0x00
    bool bInserted;                             // 0x18
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_1400F9010** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};

inline unsigned long long Hash(const unsigned long long& key)
{
    unsigned long long x = key;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline Node_1400F9010** FindLink(Node_1400F9010** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}
struct Found_140183930
{
    Node_1400F9010* pNode;
    Node_1400F9010** ppBucket;
};

struct IdObjectMap_1400F9010 : BlzIntHashTable
{
    InsertResult_1400F9010 Emplace(const unsigned long long& key, Owned_1400F9010&& value);   // 0x00000001400F9010
    Found_140183930 Find(const unsigned long long& key)
    {
        if (!ppBuckets)
            return Found_140183930{ nullptr, ppBuckets + nBucketCount };
        const unsigned long long nIndex = Hash(key) & (nBucketCount - 1);
        Node_1400F9010* pNode = *FindLink(&ppBuckets[nIndex], key);
        return Found_140183930{ pNode, &ppBuckets[pNode ? nIndex : nBucketCount] };
    }
};

// 0x0000000140183930
void sub_0000000140183930(IdObjectMap_1400F9010* pMap, void* pUnused, const void* pValue)
{
    unsigned long long nKey = 0x838E27F92C679132ull;
    Found_140183930 tFound = pMap->Find(nKey);
    if (!tFound.pNode)
    {
        Object_1400F9010* pObject = static_cast<Object_1400F9010*>(GetAllocator()->Allocate(sizeof(Object_1400F9010), 16));
        if (pObject)
        {
            pObject->p0 = nullptr;
            pObject->p8 = nullptr;
            pObject->pBuffer = nullptr;
            pObject->bNew = true;
        }
        pMap->Emplace(nKey, Owned_1400F9010(pObject));
        tFound = pMap->Find(nKey);
    }
    Object_1400F9010* pObject = tFound.pNode->tValue.p;
    pObject->bNew = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(pObject), pValue, 4);
}
