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

__forceinline void Free_140EB9A20(void* p)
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
            Free_140EB9A20(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern const char g_00000001416695D0[];   // 0x00000001416695D0

// Holds a counted object.
template <class T>
struct Ref_140EB9A20
{
    T* pShared;                             // 0x00

    __forceinline Ref_140EB9A20() : pShared(nullptr) {}
    __forceinline Ref_140EB9A20(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140EB9A20(const Ref_140EB9A20& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140EB9A20()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_140EB9A20& t)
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
struct Text_140EB9A20 : Shared_00000001405A5060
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
struct Name_140EB9A20
{
    Ref_140EB9A20<Text_140EB9A20> tText;

    __forceinline const char* Data() const { const Text_140EB9A20* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_140EB9A20* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_140EB9A20
{
    Ref_140EB9A20<Shared_00000001405A5060> tObject;   // 0x00
    unsigned int n8;                        // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140EB9A20 : Shared_00000001405A5060
{
    Link_140EB9A20* pPrevious;              // 0x10
    Link_140EB9A20* pNext;                  // 0x18

    __forceinline Link_140EB9A20() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
void sub_000000014077E7D0(Node_7EF8F0* p);   // 0x000000014077E7D0
struct __declspec(novtable) NodeBase_140EB9A20 : Link_140EB9A20
{
    __forceinline NodeBase_140EB9A20() { *(const void**)this = g_00000001416695D0; }
};
struct __declspec(novtable) Node_140EB9A20 : NodeBase_140EB9A20
{
    Name_140EB9A20 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140EB9A20 tValue;                 // 0x30

    __forceinline Node_140EB9A20(const Name_140EB9A20& tKeyIn, unsigned int nHashIn, const Value_140EB9A20& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140EB9A20(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Table_140EB9A20
{
    unsigned int nBuckets;                  // 0x00
    Ref_140EB9A20<Link_140EB9A20>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_140EB9A20* Insert(const Name_140EB9A20& tKey, const Value_140EB9A20& tValue);
};

__forceinline unsigned int HashOf_140EB9A20(const char* pText, unsigned int nLength) { return sub_00000001407762A0(pText, nLength, nLength); }

__forceinline void Set_140EB9A20(Link_140EB9A20** ppLink, Link_140EB9A20* p) { sub_00000001405AD780((SharedRef_00000001405A5060*)ppLink, p); }
// Puts pNode behind tAfter.
__forceinline void InsertAfter_140EB9A20(Link_140EB9A20* pNode, Ref_140EB9A20<Link_140EB9A20> tAfter)
{
    sub_000000014077E7D0((Node_7EF8F0*)pNode);
    Set_140EB9A20(&pNode->pNext, tAfter.pShared->pNext);
    if (pNode->pNext)
        Set_140EB9A20(&pNode->pNext->pPrevious, pNode);
    ((Ref_140EB9A20<Link_140EB9A20>&)pNode->pPrevious).Assign(tAfter);
    Set_140EB9A20(&pNode->pPrevious->pNext, pNode);
}

// Adds a value under a name; null when there is no memory for it.
// 0x0000000140EB9A20
Value_140EB9A20* Table_140EB9A20::Insert(const Name_140EB9A20& tKey, const Value_140EB9A20& tValue)
{
    const unsigned int nHash = HashOf_140EB9A20(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_140EB9A20(sizeof(Node_140EB9A20), 0x10);
    const Ref_140EB9A20<Node_140EB9A20> tNode(pMemory ? new (pMemory) Node_140EB9A20(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        InsertAfter_140EB9A20(tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_140EB9A20<Link_140EB9A20>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}
