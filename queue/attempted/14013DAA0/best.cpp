#include <new>
#include <intrin.h>

struct IAllocator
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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// Installs the default allocator on first use.
__forceinline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A named event with a copy of its value.
struct Object_1400F9010
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    Object_1400F9010() : nManager(0), nEvent(0), pData(nullptr), bFlag(true) {}
    __forceinline ~Object_1400F9010()
    {
        if (pData)
            reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pData);
    }
};
struct Tag_14013DAA0 {};
inline void* operator new(unsigned long long, void* pWhere, Tag_14013DAA0) noexcept { return pWhere; }
__forceinline Object_1400F9010* Create_14013DAA0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_1400F9010), 16);
    Object_1400F9010* pNew = static_cast<Object_1400F9010*>(pMemory);
    if (pNew)
    {
        for (int i = 0; i < 8; ++i)
            reinterpret_cast<unsigned char*>(&pNew->nManager)[i] = 0;
        pNew->nEvent = 0;
        pNew->pData = 0;
        pNew->bFlag = true;
    }
    return static_cast<Object_1400F9010*>(pMemory);
}
struct Buffer_1406577E0;
__declspec(noalias) void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// Owns its object.
struct Owned_1400F9010
{
    Object_1400F9010* p;

    explicit Owned_1400F9010(Object_1400F9010* pObject) : p(pObject) {}
    __forceinline ~Owned_1400F9010() 
    {
        Object_1400F9010* pOld = p;
        if (pOld)
        {
            pOld->~Object_1400F9010();
            GetAllocator()->Free(pOld);
        }
    }
};

struct Node_1400F9010
{
    Node_1400F9010* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_1400F9010* pValue;               // 0x10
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

inline Node_1400F9010** FindLink(Node_1400F9010** link, const unsigned long long& key)
{
    Node_1400F9010* node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Place_14013DAA0
{
    Node_1400F9010* pNode;                  // 0x00
    Node_1400F9010** ppBucket;              // 0x08

    Place_14013DAA0() {}
    Place_14013DAA0(Node_1400F9010* p, Node_1400F9010** pp) : pNode(p), ppBucket(pp) {}
};

struct InsertResult_1400F9010
{
    Node_1400F9010* pNode;                  // 0x00
    Node_1400F9010** ppBucket;              // 0x08
    Node_1400F9010** ppEnd;                 // 0x10
    bool bInserted;                         // 0x18

};

struct IdObjectMap_1400F9010
{
    unsigned long long nBucketCount;        // 0x00
    Node_1400F9010** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __declspec(noalias) InsertResult_1400F9010 Emplace(const unsigned long long& key, Owned_1400F9010&& value);   // 0x00000001400F9010

    __forceinline Node_1400F9010* Lookup(const unsigned long long& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink(&ppBuckets[Hash(nKey) & (nBucketCount - 1)], nKey);
    }
    __forceinline Place_14013DAA0* Find(Place_14013DAA0* pOut, const unsigned long long& nKey) const
    {
        const unsigned long long nCount = nBucketCount;
        Node_1400F9010** pp = ppBuckets;
        if (!pp)
        {
            pOut->pNode = reinterpret_cast<Node_1400F9010*>(pp);
            pOut->ppBucket = pp + nCount;
            return pOut;
        }
        unsigned long long nIndex = Hash(nKey) & (nCount - 1);
        Node_1400F9010* pNode = *FindLink(&pp[nIndex], nKey);
        unsigned long long nPlace = pNode != nullptr ? nIndex : nCount;
        pOut->pNode = pNode;
        pOut->ppBucket = &pp[nPlace];
        return pOut;
    }
    __forceinline Object_1400F9010* Get(const unsigned long long& nKey, void*& pHome)
    {
        Node_1400F9010* pNode = Lookup(nKey);
        if (!pNode)
        {
            // non-original: the place found lies where the result of the insertion was
            // non-original: the new object's owner lies in the home slot of the unused name
            pHome = Create_14013DAA0();
            InsertResult_1400F9010 tResult = Emplace(nKey, reinterpret_cast<Owned_1400F9010&&>(pHome));
            Object_1400F9010* pLeft = static_cast<Object_1400F9010*>(pHome);
            if (pLeft)
            {
                pLeft->~Object_1400F9010();
                GetAllocator()->Free(pLeft);
            }
            Place_14013DAA0& tPlace = reinterpret_cast<Place_14013DAA0&>(tResult);
            struct { Place_14013DAA0 t; void* pPad; } tFrame;
            Place_14013DAA0& tFound = tFrame.t;
            Find(&tFound, nKey);
            _mm_storeu_ps(reinterpret_cast<float*>(&tPlace), _mm_loadu_ps(reinterpret_cast<const float*>(&tFound)));
            pNode = *static_cast<Node_1400F9010* volatile*>(&tPlace.pNode);
        }
        return pNode->pValue;
    }
};

struct Src_1 { const void* p; };
struct Nam_1 { void* v; };
struct Map_1 { IdObjectMap_1400F9010* p; };
// Sets the 8-byte value kept under one fixed name (its hash is a constant here), adding the entry when it is new.
// 0x000000014013DAA0
void sub_000000014013DAA0(IdObjectMap_1400F9010* pMap, Nam_1 tName, Src_1 tSource)
{
    Object_1400F9010* pValue = pMap->Get(0x2515a21977428376ull, tName.v);
    pValue->bFlag = false;
    const Src_1& t = tSource;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(pValue), t.p, 8);
}
