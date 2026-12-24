// iblis: std:c++17
#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct File_141342AC0;
struct RefBase_141342AC0
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Shared_141342AC0
{
    File_141342AC0* pObject;               // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Shared_141342AC0() : pObject(nullptr), pRep(nullptr) {}
    Shared_141342AC0(File_141342AC0* p, RefCount_0000000140847080* pR) { pObject = p; pRep = pR; }
    Shared_141342AC0(Shared_141342AC0&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    void Swap(Shared_141342AC0& t)
    {
        File_141342AC0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_0000000140847080* pR = pRep;
        pRep = t.pRep;
        t.pRep = pR;
    }
    Shared_141342AC0& operator=(Shared_141342AC0&& t) { Shared_141342AC0(static_cast<Shared_141342AC0&&>(t)).Swap(*this); return *this; }
    ~Shared_141342AC0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Node_141342AC0
{
    Node_141342AC0* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Shared_141342AC0 tValue;               // 0x10
};
inline unsigned long long Hash_141342AC0(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220
struct Files_141342AC0
{
    unsigned long long nBuckets;            // 0x00
    Node_141342AC0** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    static Node_141342AC0** FindLink(Node_141342AC0** ppLink, unsigned long long nKey)
    {
        for (Node_141342AC0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        return ppLink;
    }
    Node_141342AC0* Insert(Node_141342AC0** ppBucket, const unsigned long long& nKey)
    {
        Node_141342AC0* pNode = static_cast<Node_141342AC0*>(sub_0000000140BB4BD0()->Allocate(sizeof(Node_141342AC0), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        ::new (&pNode->tValue) Shared_141342AC0();
        *ppBucket = pNode;
        ++nCount;
        if (static_cast<float>(nCount) / static_cast<float>(nBuckets) > fMaxLoad)
            sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBuckets * 2);
        return pNode;
    }
    Shared_141342AC0& operator[](const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBuckets);
        Node_141342AC0** ppBucket = &ppBuckets[Hash_141342AC0(nKey) & (nBuckets - 1)];
        Node_141342AC0* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            pNode = Insert(ppBucket, nKey);
        return pNode->tValue;
    }
};
struct Queue_141343000;
struct String_140035890;
struct Weak_141343000;
struct Bound_141343000
{
    void* pLoader;                          // 0x00
    unsigned long long nId;                 // 0x08
};
struct Block_141343000
{
    char a[0x58];

    Block_141343000(Queue_141343000* pQueue, const String_140035890& tPath, const Weak_141343000& tOwner, const Bound_141343000& tDone);   // 0x0000000141343000
};
inline Shared_141342AC0 MakeFile_141342AC0(Queue_141343000* pQueue, const String_140035890& tPath, const Weak_141343000& tOwner, const Bound_141343000& tDone)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_141343000), 16);
    Block_141343000* pBlock = !pMemory ? nullptr : ::new (pMemory) Block_141343000(pQueue, tPath, tOwner, tDone);
    return Shared_141342AC0(reinterpret_cast<File_141342AC0*>(pBlock->a + 0x10), reinterpret_cast<RefCount_0000000140847080*>(pBlock));
}
struct Loader_141342AC0
{
    void* p00;                              // 0x00
    Queue_141343000* pQueue;                // 0x08
    unsigned long long nLastId;             // 0x10
    Files_141342AC0 tFiles;                // 0x18

    void Load(const String_140035890& tPath, const Weak_141343000& tOwner);
};

// Starts to load a file and keeps it under the next number.
// 0x0000000141342AC0
void Loader_141342AC0::Load(const String_140035890& tPath, const Weak_141343000& tOwner)
{
    ++nLastId;
    const unsigned long long nId = nLastId;
    Shared_141342AC0 tFile = MakeFile_141342AC0(pQueue, tPath, tOwner, Bound_141343000{this, nId});
    tFiles[nId] = static_cast<Shared_141342AC0&&>(tFile);
}
