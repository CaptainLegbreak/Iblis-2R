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

struct PortMapping;
struct RefBase_1413911F0
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct Shared_1413911F0
{
    PortMapping* pObject;               // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Shared_1413911F0() : pObject(nullptr), pRep(nullptr) {}
    Shared_1413911F0(PortMapping* p, RefCount_0000000140847080* pR) { pObject = p; pRep = pR; }
    Shared_1413911F0(Shared_1413911F0&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    void Swap(Shared_1413911F0& t)
    {
        PortMapping* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_0000000140847080* pR = pRep;
        pRep = t.pRep;
        t.pRep = pR;
    }
    Shared_1413911F0& operator=(Shared_1413911F0&& t) { Shared_1413911F0(static_cast<Shared_1413911F0&&>(t)).Swap(*this); return *this; }
    ~Shared_1413911F0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Node_1413911F0
{
    Node_1413911F0* pNext;                 // 0x00
    unsigned short nKey;                // 0x08
    Shared_1413911F0 tValue;               // 0x10
};
inline unsigned long long Hash_1413911F0(const unsigned short& n)
{
    unsigned long long x = n;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
struct U16HashTable_1404C45E0;
void sub_00000001404C45E0(U16HashTable_1404C45E0* pMap, unsigned long long nRequested);   // 0x00000001404C45E0
struct Files_1413911F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413911F0** ppBuckets;            // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    static Node_1413911F0** FindLink(Node_1413911F0** ppLink, unsigned short nKey)
    {
        for (Node_1413911F0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        return ppLink;
    }
    Node_1413911F0* Insert(Node_1413911F0** ppBucket, const unsigned long long& nKey)
    {
        Node_1413911F0* pNode = static_cast<Node_1413911F0*>(sub_0000000140BB4BD0()->Allocate(sizeof(Node_1413911F0), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        ::new (&pNode->tValue) Shared_1413911F0();
        *ppBucket = pNode;
        ++nCount;
        if (static_cast<float>(nCount) / static_cast<float>(nBuckets) > fMaxLoad)
            sub_00000001404C45E0(reinterpret_cast<U16HashTable_1404C45E0*>(this), nBuckets * 2);
        return pNode;
    }
    Shared_1413911F0& operator[](const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001404C45E0(reinterpret_cast<U16HashTable_1404C45E0*>(this), nBuckets);
        Node_1413911F0** ppBucket = &ppBuckets[Hash_1413911F0(nKey) & (nBuckets - 1)];
        Node_1413911F0* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            pNode = Insert(ppBucket, nKey);
        return pNode->tValue;
    }
};
template <class... A> struct Function;
struct PortMapping
{
    char a[0x38];

    PortMapping(unsigned short nPort, const Function<bool, unsigned int, unsigned short>& tTheDone);   // 0x000000014138E890
};
struct CountsBase_1413911F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    CountsBase_1413911F0() : nUses(1), nWeaks(1) {}
};
struct Counts_1413911F0 : CountsBase_1413911F0
{
    union { PortMapping tObject; };        // 0x10

    Counts_1413911F0(unsigned short nPort, const Function<bool, unsigned int, unsigned short>& tDone) : tObject(nPort, tDone) { }
    ~Counts_1413911F0();
    virtual void Destroy();                 // 0x0
    virtual void DeleteThis();              // 0x0
};
inline Shared_1413911F0 Make_1413911F0(const unsigned short& nPort, const Function<bool, unsigned int, unsigned short>& tDone)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Counts_1413911F0), 16);
    if (pMemory)
        ::new (pMemory) Counts_1413911F0(nPort, tDone);
    Counts_1413911F0* pBlock = static_cast<Counts_1413911F0*>(pMemory);
    return Shared_1413911F0(&pBlock->tObject, reinterpret_cast<RefCount_0000000140847080*>(pBlock));
}
struct Mapper_1413911F0
{
    char unk0x00[0x28];
    Files_1413911F0 tPorts;                         // 0x28

    void Map(unsigned short nPort, const Function<bool, unsigned int, unsigned short>& tDone);
};

// Asks the name service to open a port, and keeps the answer under its number.
// 0x00000001413911F0
void Mapper_1413911F0::Map(unsigned short nPort, const Function<bool, unsigned int, unsigned short>& tDone)
{
    Shared_1413911F0 tMapping = Make_1413911F0(nPort, tDone);
    tPorts[nPort] = static_cast<Shared_1413911F0&&>(tMapping);
}
