#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001416695D0[];   // 0x00000001416695D0
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
namespace
{
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x00000001405AD780
__declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}

static __forceinline void Release_14077EC70(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Node_7EF8F0;
struct NodeRef_14077EC70
{
    Node_7EF8F0* pNode;
    NodeRef_14077EC70(Node_7EF8F0* pNodeIn) : pNode(pNodeIn) { if (pNode) _InterlockedIncrement(&((Shared_00000001405A5060*)pNode)->nRefs); }
    NodeRef_14077EC70(const NodeRef_14077EC70& other) : pNode(other.pNode) { if (pNode) _InterlockedIncrement(&((Shared_00000001405A5060*)pNode)->nRefs); }
    ~NodeRef_14077EC70() { Release_14077EC70((Shared_00000001405A5060*)pNode); }
};
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tParent);   // 0x000000014077EC70

// A shared string; the length's top bit clear says the text is not inside.
struct String_1407897D0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    unsigned int nLength : 30;              // 0x10
    unsigned int nFlag30 : 1;
    unsigned int bHeap : 1;
    bool IsHeap() const { return ((const int*)this)[4] < 0; }
    char unk0x14[0x0C];                     // 0x14
    char aText[1];                          // 0x20
};
struct StringRef_1407897D0
{
    String_1407897D0* pString;

    StringRef_1407897D0(const StringRef_1407897D0& other) : pString(other.pString) { if (pString) _InterlockedIncrement(&pString->nRefs); }
    unsigned int Length() const { return pString ? pString->nLength : 0; }
    const char* Text() const
    {
        if (!pString)
            return nullptr;
        const char* pText = pString->aText;
        if (((const int*)pString)[4] < 0)
            pText = *(const char* const*)pText;
        return pText;
    }
};

struct NodeBase_1407897D0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    Shared_00000001405A5060* pPrevious;     // 0x10
    Shared_00000001405A5060* pNext;         // 0x18

    NodeBase_1407897D0()
    {
        nRefs = 0;
        nUnk0C = 0;
        pPrevious = nullptr;
        pNext = nullptr;
        pVtbl = g_00000001416695D0;
    }
};
struct Node_1407897D0 : NodeBase_1407897D0
{
    StringRef_1407897D0 tKey;               // 0x20
    unsigned int nHash;                     // 0x28
    StringRef_1407897D0 tValue;             // 0x30

    Node_1407897D0(const StringRef_1407897D0& tKeyIn, unsigned int nHashIn, const StringRef_1407897D0& tValueIn)
        : NodeBase_1407897D0(), tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn)
    {
    }
};
struct Map_1407897D0
{
    unsigned int nBuckets;                  // 0x00
    SharedRef_00000001405A5060* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10
    int nCount;                             // 0x14
};

// Adds a string pair to the map and returns its value's place; null when there is no memory for the node.
// 0x00000001407897D0
__declspec(noinline) StringRef_1407897D0* sub_00000001407897D0(Map_1407897D0* pMap, const StringRef_1407897D0& tKey, const StringRef_1407897D0& tValue)
{
    unsigned int nLength;
    const char* pText;
    if (String_1407897D0* pString = tKey.pString)
    {
        nLength = *(const volatile unsigned int*)((const char*)pString + 0x10) & 0x3FFFFFFF;   // non-original: volatile keeps this read apart from the flag's
        pText = pString->aText;
        if (pString->IsHeap())
            pText = *(const char* const*)pText;
    }
    else
    {
        nLength = 0;
        pText = nullptr;
    }
    unsigned int nHash = sub_00000001407762A0(pText, nLength, nLength);
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(sizeof(Node_1407897D0), 16, 0);
    else
        pMemory = sub_0000000140771E50(sizeof(Node_1407897D0), 16, 0);
    StringRef_1407897D0* pResult = nullptr;
    if (pMemory)
    {
        Node_1407897D0* pNode = new (pMemory) Node_1407897D0(tKey, nHash, tValue);
        NodeRef_14077EC70 tNode((Node_7EF8F0*)pNode);
        unsigned int nBucket = (pMap->nBuckets - 1) & nHash;
        if (nBucket < pMap->nFirst)
            pMap->nFirst = nBucket;
        if (pMap->pBuckets[nBucket].pShared)
            sub_000000014077EC70(tNode.pNode, (Node_7EF8F0*)pMap->pBuckets[nBucket].pShared);
        sub_00000001405AD780(&pMap->pBuckets[nBucket], (Shared_00000001405A5060*)tNode.pNode);
        ++pMap->nCount;
        pResult = &pNode->tValue;
    }
    return pResult;
}
}

struct CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

inline void Release2(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}
inline void Free(Shared_00000001405A5060* p)
{
    p->Destroy(0);
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Holds one count of a shared object.
struct Steal {};
template<class T> struct Ref : SharedRef_00000001405A5060
{
    Ref() { pShared = nullptr; }
    Ref(T* p) { pShared = (Shared_00000001405A5060*)p; if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref(const Ref& t) { pShared = t.pShared; if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    Ref(Ref& t, Steal) { pShared = t.pShared; t.pShared = nullptr; }
    ~Ref()
    {
        Shared_00000001405A5060* const p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Free(p);
    } 
    Ref& operator=(const Ref& t) { sub_00000001405AD780(this, t.pShared); return *this; }
    T* operator->() const { return (T*)pShared; }
    T* Get() const { return (T*)pShared; }
};

struct Text_140783E50
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
Ref<String_1407897D0> sub_0000000140773860(const char* pText, unsigned int nLength);   // 0x0000000140773860

struct StringRef : SharedRef_00000001405A5060
{
    StringRef(const Text_140783E50& t)
    {
        if (t.nLength == 0)
            pShared = nullptr;
        else
            Set(sub_0000000140773860(t.pText, t.nLength));
    }
    void Set(const Ref<String_1407897D0>& t) { pShared = t.pShared; if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    ~StringRef()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    static void Free(Shared_00000001405A5060* p)
    {
        p->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(p, 0);
        else
            sub_0000000140771F10(p, 0);
    }
};

struct Resource;
inline const Ref<Resource>* Add2(Map_1407897D0& t, const StringRef& tKey, Resource* p) { Map_1407897D0* const m = &t; return (const Ref<Resource>*)sub_00000001407897D0(m, (const StringRef_1407897D0&)tKey, (const StringRef_1407897D0&)(const Ref<Resource>&)Ref<Resource>(p)); }
struct Resource
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    Ref<String_1407897D0> tName;            // 0x10
    char a18[0x38 - 0x18];
    struct Registry_140783E50* pRegistry;   // 0x38
};
struct Registry_140783E50
{
    void* a00[2];
    Map_1407897D0 tMap;                     // 0x10
    CRITICAL_SECTION tLock;                 // 0x28

};
void sub_000000014078AC50(Registry_140783E50* pOwner, void* pArg, unsigned int nArg);   // 0x000000014078AC50

struct Lock
{
    CRITICAL_SECTION* const p;
    Lock(CRITICAL_SECTION& t) : p(&t) { EnterCriticalSection(p); }
    ~Lock() { LeaveCriticalSection(p); }
};

struct LockC { CRITICAL_SECTION* r; LockC(Registry_140783E50*& t) : r(&t->tLock) { EnterCriticalSection(r); } ~LockC() { LeaveCriticalSection(r); } };
struct Owner8 { Registry_140783E50* const& p; };
inline bool Put(Map_1407897D0& t, const StringRef& tKey, Resource* p, Ref<Resource>& tOut) { const Ref<Resource>* const r = Add2(t, tKey, p); if (!r) return false; tOut = *r; return true; }
inline bool Put2(Map_1407897D0& t, const StringRef& tKey, Resource* p, Ref<Resource>& tOut) { bool b = false; const Ref<Resource>* const r = Add2(t, tKey, p); if (r) { b = true; tOut = *r; } return b; }
#define CALL(v) (const Ref<Resource>*)sub_00000001407897D0(m, (const StringRef_1407897D0&)tKey, (const StringRef_1407897D0&)(v))
inline const Ref<Resource>* Add7(Map_1407897D0& t, const StringRef& tKey, Resource* p) { Map_1407897D0* const m = &t; const Ref<Resource>* r = nullptr; { Ref<Resource> v(p); r = CALL(v); } return r; }
inline const Ref<Resource>* Add8(Map_1407897D0& t, const StringRef& tKey, Resource* p) { Map_1407897D0* const m = &t; Ref<Resource> v(p); const Ref<Resource>* const r = CALL(v); const Ref<Resource>* const q = r; return q; }
inline const Ref<Resource>* Add9(Map_1407897D0& t, const StringRef& tKey, Resource* p) { Map_1407897D0* const m = &t; struct { const Ref<Resource>* r; } h; { Ref<Resource> v(p); h.r = CALL(v); } return h.r; }
// Files a resource under its name, and tells the listeners when it is the one kept under that name.
// 0x0000000140783E50
Ref<Resource> sub_0000000140783E50(Registry_140783E50* pRegistry, const Text_140783E50& tName, Resource* pResource, unsigned int nArg)
{
     
    Ref<Resource> tKept;
     
    {
        Lock tLock(pRegistry->tLock);
         
        StringRef tKey(tName);
        const Ref<Resource>* const pPlace = Add9(pRegistry->tMap, tKey, pResource);
        if (!pPlace)
            return nullptr;
        tKept = *pPlace; 
        if (!tKept.pShared)
            return nullptr;
        sub_00000001405AD780(&tKept->tName, tKey.pShared);
        const Owner8 tOwner = { pRegistry }; tKept->pRegistry = tOwner.p; 
    }
    if (pResource == tKept.Get())
        sub_000000014078AC50(pRegistry, tKept.Get(), nArg);
    return Ref<Resource>(tKept, Steal());
}
