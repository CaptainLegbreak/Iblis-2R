// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
static AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
static Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14078C340(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_00000001405A5060() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline void Release()
    {
        if (Count()-- == 1)
        {
            Destroy(0);
            Free_14078C340(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern const char g_0000000141668FF8[];   // 0x0000000141668FF8

// Holds a counted object.
template <class T>
struct Ref_14078C340
{
    T* pShared;                             // 0x00

    __forceinline Ref_14078C340() : pShared(nullptr) {}
    __forceinline Ref_14078C340(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_14078C340(const Ref_14078C340& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_14078C340()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_14078C340& t)
    {
        if (t.pShared == pShared)
            return;
        if (t.pShared)
            t.pShared->AddRef();
        T* const pOld = pShared;
        pShared = t.pShared;
        if (pOld)
            pOld->Release();
    }
};

// The characters of a shared text.
struct Text_14078C340 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        if (nLength < 0)
            return *(const char* const*)aText;
        return aText;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
};
struct Name_14078C340
{
    Ref_14078C340<Text_14078C340> tText;

    __forceinline const char* Data() const { const Text_14078C340* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_14078C340* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_14078C340;
void sub_000000014077E430(Value_14078C340* pTo, const Value_14078C340* pFrom);   // 0x000000014077E430
struct Value_14078C340
{
    void* aData[10];                        // 0x00

    __forceinline Value_14078C340(const Value_14078C340& t) { sub_000000014077E430(this, &t); }
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_14078C340 : Shared_00000001405A5060
{
    Link_14078C340* pPrevious;              // 0x10
    Link_14078C340* pNext;                  // 0x18

    __forceinline Link_14078C340() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
struct NodeRef_14077EC70;
struct __declspec(novtable) NodeBase_14078C340 : Link_14078C340
{
    __forceinline NodeBase_14078C340() { *(const void**)this = g_0000000141668FF8; }
};
struct __declspec(novtable) Node_14078C340 : NodeBase_14078C340
{
    Name_14078C340 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_14078C340 tValue;                 // 0x30

    __forceinline Node_14078C340(const Name_14078C340& tKeyIn, unsigned int nHashIn, const Value_14078C340& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_14078C340(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct ClassMap
{
    unsigned int nBuckets;                  // 0x00
    Ref_14078C340<Link_14078C340>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline ClassMap() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) { Rehash(0x200); }
    __forceinline explicit ClassMap(unsigned int nNew);
    __forceinline ~ClassMap();
    __forceinline void Rehash(unsigned int nNew);
    __declspec(noinline) Value_14078C340* Insert(const Name_14078C340& tKey, const Value_14078C340& tValue);
};

__forceinline unsigned int HashOf_14078C340(const char* pText, unsigned int nLength) { return sub_00000001407762A0(pText, nLength, nLength); }

struct NodeRef_14077EC70
{
    Link_14078C340* pNode;

    __forceinline NodeRef_14077EC70(Link_14078C340* p) : pNode(p) { if (p) p->AddRef(); }
    __forceinline NodeRef_14077EC70(const NodeRef_14077EC70& t) : pNode(t.pNode) { if (pNode) pNode->AddRef(); }
    ~NodeRef_14077EC70();
};
// Puts pNode behind tAfter.
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tAfter);   // 0x000000014077EC70

// Adds a value under a name; null when there is no memory for it.
// 0x000000014078C6C0
Value_14078C340* ClassMap::Insert(const Name_14078C340& tKey, const Value_14078C340& tValue)
{
    const unsigned int nHash = HashOf_14078C340(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_14078C340(sizeof(Node_14078C340), 0x10);
    const Ref_14078C340<Node_14078C340> tNode(pMemory ? new (pMemory) Node_14078C340(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        sub_000000014077EC70((Node_7EF8F0*)tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_14078C340<Link_14078C340>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}

struct Item_14078AEF0;
void sub_000000014078AF50(Item_14078AEF0* p);   // 0x000000014078AF50
// Empties a table, whose first bucket in use becomes the end.
// 0x000000014078C610
static __declspec(noinline) void sub_000000014078C610(ClassMap* pTable)
{
    pTable->nCount = 0;
    pTable->nFirst = pTable->nBuckets;
    for (unsigned int i = 0; i < pTable->nBuckets; ++i)
    {
        if (pTable->pBuckets[i].pShared)
            sub_000000014078AF50((Item_14078AEF0*)pTable->pBuckets[i].pShared);
        pTable->pBuckets[i].Assign(nullptr);
    }
}

__forceinline ClassMap::ClassMap(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Ref_14078C340<Link_14078C340>*)Allocate_14078C340(nBuckets * sizeof(void*), 8);
    if (pBuckets)
    {
        memset(pBuckets, 0, nNew * sizeof(void*));
        nFirst = nBuckets;
    }
    else
        nBuckets = 0;
}
__forceinline ClassMap::~ClassMap()
{
    sub_000000014078C610(this);
    if (pBuckets)
        Free_14078C340(pBuckets);
}
__forceinline void ClassMap::Rehash(unsigned int nNew)
{
    ClassMap tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_14078C340* p = (Node_14078C340*)pBuckets[i].pShared; p; p = (Node_14078C340*)p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Ref_14078C340<Link_14078C340>* const pp = tNew.pBuckets;
    const unsigned int nF = tNew.nFirst;
    const unsigned int nC = tNew.nCount;
    tNew.nBuckets = nBuckets;
    tNew.pBuckets = pBuckets;
    tNew.nFirst = nFirst;
    const unsigned int nOwn = nCount;
    nCount = nC;
    tNew.nCount = nOwn;
    nBuckets = n;
    pBuckets = pp;
    nFirst = nF;
}


struct Service_14078C550
{
    char a00[0x88];

    Service_14078C550();   // 0x000000014078A630
};
static Service_14078C550* g_0000000141CFAF28;   // 0x0000000141CFAF28
static ClassMap* g_0000000141CFAF30;   // 0x0000000141CFAF30

template <class T>
__forceinline T* New_14078C340()
{
    void* const pMemory = Allocate_14078C340(sizeof(T), 8);
    if (pMemory)
        return new (pMemory) T;
    return nullptr;
}

// Makes the system and its table of values; false when there is no memory for the system.
// 0x000000014078C340
bool sub_000000014078C340()
{
    g_0000000141CFAF28 = New_14078C340<Service_14078C550>();
    if (!g_0000000141CFAF28)
        return false;
    g_0000000141CFAF30 = New_14078C340<ClassMap>();
    return true;
}
