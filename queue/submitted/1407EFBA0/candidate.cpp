// iblis: std:c++17
#include <atomic>
#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407EFBA0(void* p)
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
            Free_1407EFBA0(this);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407EFD10(const char* pText);   // 0x00000001407EFD10
struct NameRef_0000000140613F70
{
    Shared_0000000140614050* pShared;       // 0x00
    NameRef_0000000140613F70(const char* szName);   // 0x0000000140613F70
};
extern const char g_0000000141756120[];   // 0x0000000141756120

// Holds a counted object.
template <class T>
struct Ref_1407EFBA0
{
    T* pShared;                             // 0x00

    __forceinline Ref_1407EFBA0() : pShared(nullptr) {}
    __forceinline Ref_1407EFBA0(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407EFBA0(const Ref_1407EFBA0& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407EFBA0()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_1407EFBA0& t)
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

struct Value_1407EFBA0;
void sub_00000001407EF550(Value_1407EFBA0* pTo, const Value_1407EFBA0* pFrom);   // 0x00000001407EF550
struct Value_1407EFBA0
{
    void* aData[10];                        // 0x00

    __forceinline Value_1407EFBA0(const Value_1407EFBA0& t) { sub_00000001407EF550(this, &t); }
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_1407EFBA0 : Shared_0000000140614050
{
    Link_1407EFBA0* pPrevious;              // 0x10
    Link_1407EFBA0* pNext;                  // 0x18

    __forceinline Link_1407EFBA0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
struct NodeRef_1407EFD90;
struct __declspec(novtable) NodeBase_1407EFBA0 : Link_1407EFBA0
{
    __forceinline NodeBase_1407EFBA0() { *(const void**)this = g_0000000141756120; }
};
struct __declspec(novtable) Node_1407EFBA0 : NodeBase_1407EFBA0
{
    NameRef_0000000140613F70 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_1407EFBA0 tValue;                 // 0x30

    __forceinline Node_1407EFBA0(const char* const& tKeyIn, unsigned int nHashIn, const Value_1407EFBA0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_1407EFBA0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Table_1407EFBA0
{
    unsigned int nBuckets;                  // 0x00
    Ref_1407EFBA0<Link_1407EFBA0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_1407EFBA0* Insert(const char* const& tKey, const Value_1407EFBA0& tValue);
};


struct NodeRef_1407EFD90
{
    Link_1407EFBA0* pNode;

    __forceinline NodeRef_1407EFD90(Link_1407EFBA0* p) : pNode(p) { if (p) p->AddRef(); }
    __forceinline NodeRef_1407EFD90(const NodeRef_1407EFD90& t) : pNode(t.pNode) { if (pNode) pNode->AddRef(); }
    ~NodeRef_1407EFD90();
};
// Puts pNode behind tAfter.
void sub_00000001407EFD90(Node_7EF8F0* pNode, NodeRef_1407EFD90 tAfter);   // 0x00000001407EFD90

// Adds a value under a name; null when there is no memory for it.
// 0x00000001407EFBA0
Value_1407EFBA0* Table_1407EFBA0::Insert(const char* const& tKey, const Value_1407EFBA0& tValue)
{
    const unsigned int nHash = sub_00000001407EFD10(tKey);
    void* const pMemory = Allocate_1407EFBA0(sizeof(Node_1407EFBA0), 0x10);
    const Ref_1407EFBA0<Node_1407EFBA0> tNode(pMemory ? new (pMemory) Node_1407EFBA0(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        sub_00000001407EFD90((Node_7EF8F0*)tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_1407EFBA0<Link_1407EFBA0>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}
