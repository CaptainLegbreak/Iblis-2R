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

__forceinline void Free_1407FD7E0(void* p)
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
            Free_1407FD7E0(this);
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
struct Ref_1407FD7E0
{
    T* pShared;                             // 0x00

    __forceinline Ref_1407FD7E0() : pShared(nullptr) {}
    __forceinline Ref_1407FD7E0(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407FD7E0(const Ref_1407FD7E0& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407FD7E0()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_1407FD7E0& t)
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
struct Text_1407FD7E0 : Shared_0000000140614050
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
struct Name_1407FD7E0
{
    Ref_1407FD7E0<Text_1407FD7E0> tText;

    __forceinline const char* Data() const { const Text_1407FD7E0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_1407FD7E0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_1407FD7E0;
void sub_00000001407EF550(Value_1407FD7E0* pTo, const Value_1407FD7E0* pFrom);   // 0x00000001407EF550
struct Value_1407FD7E0
{
    void* aData[10];                        // 0x00

    __forceinline Value_1407FD7E0(const Value_1407FD7E0& t) { sub_00000001407EF550(this, &t); }
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_1407FD7E0 : Shared_0000000140614050
{
    Link_1407FD7E0* pPrevious;              // 0x10
    Link_1407FD7E0* pNext;                  // 0x18

    __forceinline Link_1407FD7E0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
struct NodeRef_1407EFD90;
struct __declspec(novtable) NodeBase_1407FD7E0 : Link_1407FD7E0
{
    __forceinline NodeBase_1407FD7E0() { *(const void**)this = g_0000000141756120; }
};
struct __declspec(novtable) Node_1407FD7E0 : NodeBase_1407FD7E0
{
    Name_1407FD7E0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_1407FD7E0 tValue;                 // 0x30

    __forceinline Node_1407FD7E0(const Name_1407FD7E0& tKeyIn, unsigned int nHashIn, const Value_1407FD7E0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_1407FD7E0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Table_1407FD7E0
{
    unsigned int nBuckets;                  // 0x00
    Ref_1407FD7E0<Link_1407FD7E0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_1407FD7E0* Insert(const Name_1407FD7E0& tKey, const Value_1407FD7E0& tValue);
};

__forceinline unsigned int HashOf_1407FD7E0(const char* pText, unsigned int nLength) { return sub_00000001407E73C0(pText, nLength, nLength); }

struct NodeRef_1407EFD90
{
    Link_1407FD7E0* pNode;

    __forceinline NodeRef_1407EFD90(Link_1407FD7E0* p) : pNode(p) { if (p) p->AddRef(); }
    __forceinline NodeRef_1407EFD90(const NodeRef_1407EFD90& t) : pNode(t.pNode) { if (pNode) pNode->AddRef(); }
    ~NodeRef_1407EFD90();
};
// Puts pNode behind tAfter.
void sub_00000001407EFD90(Node_7EF8F0* pNode, NodeRef_1407EFD90 tAfter);   // 0x00000001407EFD90

// Adds a value under a name; null when there is no memory for it.
// 0x00000001407FD7E0
Value_1407FD7E0* Table_1407FD7E0::Insert(const Name_1407FD7E0& tKey, const Value_1407FD7E0& tValue)
{
    const unsigned int nHash = HashOf_1407FD7E0(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_1407FD7E0(sizeof(Node_1407FD7E0), 0x10);
    const Ref_1407FD7E0<Node_1407FD7E0> tNode(pMemory ? new (pMemory) Node_1407FD7E0(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        sub_00000001407EFD90((Node_7EF8F0*)tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_1407FD7E0<Link_1407FD7E0>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}
