// iblis: std:c++17
#include <atomic>
#include <new>

typedef void* (*AllocHook_140F3C030)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F3C030 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F3DD50(void* p)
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
            Free_140F3DD50(this);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern const char g_00000001417566F8[];   // 0x00000001417566F8

// Holds a counted object.
template <class T>
struct Ref_140F3DD50
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F3DD50() : pShared(nullptr) {}
    __forceinline Ref_140F3DD50(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F3DD50(const Ref_140F3DD50& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140F3DD50()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_140F3DD50& t)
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
struct Text_140F3DD50 : Shared_0000000140614050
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
struct Name_140F3DD50
{
    Ref_140F3DD50<Text_140F3DD50> tText;

    __forceinline const char* Data() const { const Text_140F3DD50* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_140F3DD50* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_140F3DD50
{
    Ref_140F3DD50<Shared_0000000140614050> tObject;   // 0x00
    unsigned int n8;                        // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140F3DD50 : Shared_0000000140614050
{
    Link_140F3DD50* pPrevious;              // 0x10
    Link_140F3DD50* pNext;                  // 0x18

    __forceinline Link_140F3DD50() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
void sub_00000001407EF8F0(Node_7EF8F0* p);   // 0x00000001407EF8F0
struct __declspec(novtable) NodeBase_140F3DD50 : Link_140F3DD50
{
    __forceinline NodeBase_140F3DD50() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_140F3DD50 : NodeBase_140F3DD50
{
    Name_140F3DD50 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140F3DD50 tValue;                 // 0x30

    __forceinline Node_140F3DD50(const Name_140F3DD50& tKeyIn, unsigned int nHashIn, const Value_140F3DD50& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140F3DD50(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Table_140F3DD50
{
    unsigned int nBuckets;                  // 0x00
    Ref_140F3DD50<Link_140F3DD50>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_140F3DD50* Insert(const Name_140F3DD50& tKey, const Value_140F3DD50& tValue);
};

__forceinline unsigned int HashOf_140F3DD50(const char* pText, unsigned int nLength) { return sub_00000001407E73C0(pText, nLength, nLength); }

__forceinline void Set_140F3DD50(Link_140F3DD50** ppLink, Link_140F3DD50* p) { sub_000000014061D0E0((SharedRef_0000000140614050*)ppLink, p); }
// Puts pNode behind tAfter.
__forceinline void InsertAfter_140F3DD50(Link_140F3DD50* pNode, Ref_140F3DD50<Link_140F3DD50> tAfter)
{
    sub_00000001407EF8F0((Node_7EF8F0*)pNode);
    Set_140F3DD50(&pNode->pNext, tAfter.pShared->pNext);
    if (pNode->pNext)
        Set_140F3DD50(&pNode->pNext->pPrevious, pNode);
    ((Ref_140F3DD50<Link_140F3DD50>&)pNode->pPrevious).Assign(tAfter);
    Set_140F3DD50(&pNode->pPrevious->pNext, pNode);
}

// Adds a value under a name; null when there is no memory for it.
// 0x0000000140F3DD50
Value_140F3DD50* Table_140F3DD50::Insert(const Name_140F3DD50& tKey, const Value_140F3DD50& tValue)
{
    const unsigned int nHash = HashOf_140F3DD50(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_140F3DD50(sizeof(Node_140F3DD50), 0x10);
    const Ref_140F3DD50<Node_140F3DD50> tNode(pMemory ? new (pMemory) Node_140F3DD50(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        InsertAfter_140F3DD50(tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_140F3DD50<Link_140F3DD50>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}
