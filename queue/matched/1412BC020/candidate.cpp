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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct File_1412BC020;
struct RefBase_1412BC020
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Shared_1412BC020
{
    File_1412BC020* pObject;               // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Shared_1412BC020() : pObject(nullptr), pRep(nullptr) {}
    Shared_1412BC020(File_1412BC020* p, RefCount_00000001407D5F40* pR) { pObject = p; pRep = pR; }
    Shared_1412BC020(Shared_1412BC020&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    void Swap(Shared_1412BC020& t)
    {
        File_1412BC020* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_00000001407D5F40* pR = pRep;
        pRep = t.pRep;
        t.pRep = pR;
    }
    Shared_1412BC020& operator=(Shared_1412BC020&& t) { Shared_1412BC020(static_cast<Shared_1412BC020&&>(t)).Swap(*this); return *this; }
    ~Shared_1412BC020()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Node_1412BC020
{
    Node_1412BC020* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Shared_1412BC020 tValue;               // 0x10
};
inline unsigned long long Hash_1412BC020(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330
struct Files_1412BC020
{
    unsigned long long nBuckets;            // 0x00
    Node_1412BC020** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    static Node_1412BC020** FindLink(Node_1412BC020** ppLink, unsigned long long nKey)
    {
        for (Node_1412BC020* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        return ppLink;
    }
    Node_1412BC020* Insert(Node_1412BC020** ppBucket, const unsigned long long& nKey)
    {
        Node_1412BC020* pNode = static_cast<Node_1412BC020*>(sub_0000000140B3AC60()->Allocate(sizeof(Node_1412BC020), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        ::new (&pNode->tValue) Shared_1412BC020();
        *ppBucket = pNode;
        ++nCount;
        if (static_cast<float>(nCount) / static_cast<float>(nBuckets) > fMaxLoad)
            sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), nBuckets * 2);
        return pNode;
    }
    Shared_1412BC020& operator[](const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), nBuckets);
        Node_1412BC020** ppBucket = &ppBuckets[Hash_1412BC020(nKey) & (nBuckets - 1)];
        Node_1412BC020* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            pNode = Insert(ppBucket, nKey);
        return pNode->tValue;
    }
};
struct Queue_1412BC560;
struct String_1400357E0;
struct Weak_1412BC560;
struct Bound_1412BC560
{
    void* pLoader;                          // 0x00
    unsigned long long nId;                 // 0x08
};
struct Block_1412BC560
{
    char a[0x58];

    Block_1412BC560(Queue_1412BC560* pQueue, const String_1400357E0& tPath, const Weak_1412BC560& tOwner, const Bound_1412BC560& tDone);   // 0x00000001412BC560
};
inline Shared_1412BC020 MakeFile_1412BC020(Queue_1412BC560* pQueue, const String_1400357E0& tPath, const Weak_1412BC560& tOwner, const Bound_1412BC560& tDone)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1412BC560), 16);
    Block_1412BC560* pBlock = !pMemory ? nullptr : ::new (pMemory) Block_1412BC560(pQueue, tPath, tOwner, tDone);
    return Shared_1412BC020(reinterpret_cast<File_1412BC020*>(pBlock->a + 0x10), reinterpret_cast<RefCount_00000001407D5F40*>(pBlock));
}
struct Loader_1412BC020
{
    void* p00;                              // 0x00
    Queue_1412BC560* pQueue;                // 0x08
    unsigned long long nLastId;             // 0x10
    Files_1412BC020 tFiles;                // 0x18

    void Load(const String_1400357E0& tPath, const Weak_1412BC560& tOwner);
};

// Starts to load a file and keeps it under the next number.
// 0x00000001412BC020
void Loader_1412BC020::Load(const String_1400357E0& tPath, const Weak_1412BC560& tOwner)
{
    ++nLastId;
    const unsigned long long nId = nLastId;
    Shared_1412BC020 tFile = MakeFile_1412BC020(pQueue, tPath, tOwner, Bound_1412BC560{this, nId});
    tFiles[nId] = static_cast<Shared_1412BC020&&>(tFile);
}
