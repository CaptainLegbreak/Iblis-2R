// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
static AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
static Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407FD460(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_0000000140614050() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline void Release()
    {
        if (Count()-- == 1)
        {
            Destroy(0);
            Free_1407FD460(this);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern const char g_0000000141756120[];   // 0x0000000141756120

// Holds a counted object.
template <class T>
struct Ref_1407FD460
{
    T* pShared;                             // 0x00

    __forceinline Ref_1407FD460() : pShared(nullptr) {}
    __forceinline Ref_1407FD460(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407FD460(const Ref_1407FD460& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407FD460()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_1407FD460& t)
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
struct Text_1407FD460 : Shared_0000000140614050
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
struct Name_1407FD460
{
    Ref_1407FD460<Text_1407FD460> tText;

    __forceinline const char* Data() const { const Text_1407FD460* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_1407FD460* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_1407FD460;
void sub_00000001407EF550(Value_1407FD460* pTo, const Value_1407FD460* pFrom);   // 0x00000001407EF550
struct Value_1407FD460
{
    void* aData[10];                        // 0x00

    __forceinline Value_1407FD460(const Value_1407FD460& t) { sub_00000001407EF550(this, &t); }
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_1407FD460 : Shared_0000000140614050
{
    Link_1407FD460* pPrevious;              // 0x10
    Link_1407FD460* pNext;                  // 0x18

    __forceinline Link_1407FD460() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
struct NodeRef_1407EFD90;
struct __declspec(novtable) NodeBase_1407FD460 : Link_1407FD460
{
    __forceinline NodeBase_1407FD460() { *(const void**)this = g_0000000141756120; }
};
struct __declspec(novtable) Node_1407FD460 : NodeBase_1407FD460
{
    Name_1407FD460 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_1407FD460 tValue;                 // 0x30

    __forceinline Node_1407FD460(const Name_1407FD460& tKeyIn, unsigned int nHashIn, const Value_1407FD460& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_1407FD460(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct ClassMap
{
    unsigned int nBuckets;                  // 0x00
    Ref_1407FD460<Link_1407FD460>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline ClassMap() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) { Rehash(0x200); }
    __forceinline explicit ClassMap(unsigned int nNew);
    __forceinline ~ClassMap();
    __forceinline void Rehash(unsigned int nNew);
    __declspec(noinline) Value_1407FD460* Insert(const Name_1407FD460& tKey, const Value_1407FD460& tValue);
};

__forceinline unsigned int HashOf_1407FD460(const char* pText, unsigned int nLength) { return sub_00000001407E73C0(pText, nLength, nLength); }

struct NodeRef_1407EFD90
{
    Link_1407FD460* pNode;

    __forceinline NodeRef_1407EFD90(Link_1407FD460* p) : pNode(p) { if (p) p->AddRef(); }
    __forceinline NodeRef_1407EFD90(const NodeRef_1407EFD90& t) : pNode(t.pNode) { if (pNode) pNode->AddRef(); }
    ~NodeRef_1407EFD90();
};
// Puts pNode behind tAfter.
void sub_00000001407EFD90(Node_7EF8F0* pNode, NodeRef_1407EFD90 tAfter);   // 0x00000001407EFD90

// Adds a value under a name; null when there is no memory for it.
// 0x00000001407FD7E0
Value_1407FD460* ClassMap::Insert(const Name_1407FD460& tKey, const Value_1407FD460& tValue)
{
    const unsigned int nHash = HashOf_1407FD460(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_1407FD460(sizeof(Node_1407FD460), 0x10);
    const Ref_1407FD460<Node_1407FD460> tNode(pMemory ? new (pMemory) Node_1407FD460(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        sub_00000001407EFD90((Node_7EF8F0*)tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_1407FD460<Link_1407FD460>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}

struct Item_1407FC010;
void sub_00000001407FC070(Item_1407FC010* p);   // 0x00000001407FC070
// Empties a table, whose first bucket in use becomes the end.
// 0x00000001407FD730
static __declspec(noinline) void sub_00000001407FD730(ClassMap* pTable)
{
    pTable->nCount = 0;
    pTable->nFirst = pTable->nBuckets;
    for (unsigned int i = 0; i < pTable->nBuckets; ++i)
    {
        if (pTable->pBuckets[i].pShared)
            sub_00000001407FC070((Item_1407FC010*)pTable->pBuckets[i].pShared);
        pTable->pBuckets[i].Assign(nullptr);
    }
}

__forceinline ClassMap::ClassMap(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Ref_1407FD460<Link_1407FD460>*)Allocate_1407FD460(nBuckets * sizeof(void*), 8);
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
    sub_00000001407FD730(this);
    if (pBuckets)
        Free_1407FD460(pBuckets);
}
__forceinline void ClassMap::Rehash(unsigned int nNew)
{
    ClassMap tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_1407FD460* p = (Node_1407FD460*)pBuckets[i].pShared; p; p = (Node_1407FD460*)p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Ref_1407FD460<Link_1407FD460>* const pp = tNew.pBuckets;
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


struct Service_1407FD670
{
    char a00[0x88];

    Service_1407FD670();   // 0x00000001407FB750
};
static Service_1407FD670* g_0000000141DEA138;   // 0x0000000141DEA138
static ClassMap* g_0000000141DEA130;   // 0x0000000141DEA130

template <class T>
__forceinline T* New_1407FD460()
{
    void* const pMemory = Allocate_1407FD460(sizeof(T), 8);
    if (pMemory)
        return new (pMemory) T;
    return nullptr;
}

// Makes the system and its table of values; false when there is no memory for the system.
// 0x00000001407FD460
bool sub_00000001407FD460()
{
    g_0000000141DEA138 = New_1407FD460<Service_1407FD670>();
    if (!g_0000000141DEA138)
        return false;
    g_0000000141DEA130 = New_1407FD460<ClassMap>();
    return true;
}
