// iblis: std:c++17
#include <atomic>
#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14078C6C0(void* p)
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
            Free_14078C6C0(this);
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
struct Ref_14078C6C0
{
    T* pShared;                             // 0x00

    __forceinline Ref_14078C6C0() : pShared(nullptr) {}
    __forceinline Ref_14078C6C0(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_14078C6C0(const Ref_14078C6C0& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_14078C6C0()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_14078C6C0& t)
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
struct Text_14078C6C0 : Shared_00000001405A5060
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
struct Name_14078C6C0
{
    Ref_14078C6C0<Text_14078C6C0> tText;

    __forceinline const char* Data() const { const Text_14078C6C0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_14078C6C0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_14078C6C0;
void sub_000000014077E430(Value_14078C6C0* pTo, const Value_14078C6C0* pFrom);   // 0x000000014077E430
struct Value_14078C6C0
{
    void* aData[10];                        // 0x00

    __forceinline Value_14078C6C0(const Value_14078C6C0& t) { sub_000000014077E430(this, &t); }
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_14078C6C0 : Shared_00000001405A5060
{
    Link_14078C6C0* pPrevious;              // 0x10
    Link_14078C6C0* pNext;                  // 0x18

    __forceinline Link_14078C6C0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
struct NodeRef_14077EC70;
struct __declspec(novtable) NodeBase_14078C6C0 : Link_14078C6C0
{
    __forceinline NodeBase_14078C6C0() { *(const void**)this = g_0000000141668FF8; }
};
struct __declspec(novtable) Node_14078C6C0 : NodeBase_14078C6C0
{
    Name_14078C6C0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_14078C6C0 tValue;                 // 0x30

    __forceinline Node_14078C6C0(const Name_14078C6C0& tKeyIn, unsigned int nHashIn, const Value_14078C6C0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_14078C6C0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Table_14078C6C0
{
    unsigned int nBuckets;                  // 0x00
    Ref_14078C6C0<Link_14078C6C0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_14078C6C0* Insert(const Name_14078C6C0& tKey, const Value_14078C6C0& tValue);
};

__forceinline unsigned int HashOf_14078C6C0(const char* pText, unsigned int nLength) { return sub_00000001407762A0(pText, nLength, nLength); }

struct NodeRef_14077EC70
{
    Link_14078C6C0* pNode;

    __forceinline NodeRef_14077EC70(Link_14078C6C0* p) : pNode(p) { if (p) p->AddRef(); }
    __forceinline NodeRef_14077EC70(const NodeRef_14077EC70& t) : pNode(t.pNode) { if (pNode) pNode->AddRef(); }
    ~NodeRef_14077EC70();
};
// Puts pNode behind tAfter.
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tAfter);   // 0x000000014077EC70

// Adds a value under a name; null when there is no memory for it.
// 0x000000014078C6C0
Value_14078C6C0* Table_14078C6C0::Insert(const Name_14078C6C0& tKey, const Value_14078C6C0& tValue)
{
    const unsigned int nHash = HashOf_14078C6C0(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_14078C6C0(sizeof(Node_14078C6C0), 0x10);
    const Ref_14078C6C0<Node_14078C6C0> tNode(pMemory ? new (pMemory) Node_14078C6C0(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        sub_000000014077EC70((Node_7EF8F0*)tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_14078C6C0<Link_14078C6C0>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}
