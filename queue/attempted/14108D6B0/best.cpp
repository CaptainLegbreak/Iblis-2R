// iblis: std:c++17
#include <atomic>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D37F34;   // 0x0000000141D37F34

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14108D6B0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    // Whether that was the last reference.
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
    __forceinline void Kill()
    {
        Destroy(0);
        Free_14108D6B0(this);
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

__forceinline void Kill(Shared_0000000140614050* p) { p->Destroy(0); Free_14108D6B0(p); }

// Holds a counted object.
template <class T>
struct Ref_14108D6B0
{
    T* pShared;                             // 0x00

    __forceinline Ref_14108D6B0() : pShared(nullptr) {}
    __forceinline Ref_14108D6B0(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_14108D6B0()
    {
        if (pShared && pShared->Drop())
        {
            T* const p = pShared;
            p->Destroy(0);
            Free_14108D6B0(p);
        }
    }
    __forceinline void operator=(const Ref_14108D6B0& t) { sub_000000014061D0E0((SharedRef_0000000140614050*)this, t.pShared); }
};

// The characters of a shared text.
struct Text_14108D6B0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
};
struct Name_14108D6B0
{
    Ref_14108D6B0<Text_14108D6B0> tText;    // 0x00

    __forceinline const char* Data() const { return tText.pShared ? tText.pShared->Data() : nullptr; }
    __forceinline bool Empty() const { const char* const sz = Data(); return !(sz && *sz); }
};

// A named object with the number of its users.
struct Node_14108D6B0 : Shared_0000000140614050
{
    Node_14108D6B0* pNext;                  // 0x10
    void* p18;                              // 0x18
    Name_14108D6B0 tName;                   // 0x20
    unsigned int nHash;                     // 0x28
    Shared_0000000140614050* pObject;       // 0x30
    int nUsers;                             // 0x38
};
struct EntryMap_140F3DB20;
struct Text_1407E5650;
bool sub_0000000140F3DB20(EntryMap_140F3DB20* pMap, const Text_1407E5650& tName);   // 0x0000000140F3DB20

struct Map_14108D6B0
{
    unsigned int nBuckets;                  // 0x00
    Node_14108D6B0** ppBuckets;             // 0x08
    unsigned int nFirst;                    // 0x10
    unsigned int nCount;                    // 0x14

    struct Iterator
    {
        Node_14108D6B0** ppBuckets;
        unsigned int nBuckets;
        unsigned int nBucket;
        Node_14108D6B0* pNode;

        __forceinline bool AtEnd() const { return nBucket == nBuckets && !pNode; }
        __forceinline void Next()
        {
            Node_14108D6B0* const p = pNode->pNext;
            pNode = p;
            if (!p)
            {
                do
                {
                    if (++nBucket >= nBuckets)
                    {
                        nBucket = nBuckets;
                        return;
                    }
                    pNode = ppBuckets[nBucket];
                } while (!pNode);
            }
        }
    };
    __forceinline Iterator Begin() const
    {
        Iterator t;
        t.ppBuckets = ppBuckets;
        t.nBuckets = nBuckets;
        t.nBucket = nFirst;
        t.pNode = nFirst != nBuckets ? ppBuckets[nFirst] : nullptr;
        return t;
    }
    __forceinline bool Remove(const Name_14108D6B0& tName) { return sub_0000000140F3DB20((EntryMap_140F3DB20*)this, (const Text_1407E5650&)tName); }
};

struct Guard_14108D6B0
{
    CRITICAL_SECTION* pLock;

    __forceinline explicit Guard_14108D6B0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_14108D6B0() { LeaveCriticalSection(pLock); }
};

// The number of this kind of object, given out on first use.
static __forceinline unsigned int TypeId_14108D6B0()
{
    if (g_0000000141D37F34 < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D37F34 < 0)
            g_0000000141D37F34 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
    }
    return g_0000000141D37F34;
}

struct ObjectRef_14108D6B0
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline ObjectRef_14108D6B0(Shared_0000000140614050* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ObjectRef_14108D6B0(const ObjectRef_14108D6B0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~ObjectRef_14108D6B0()
    {
        Shared_0000000140614050* const p = pShared;
        if (p && p->Drop())
        {
            p->Destroy(0);
            Free_14108D6B0(p);
        }
    }
};

struct Registry_14108D6B0;
// The named objects of one kind.
struct Objects_14108D6B0
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_14108D6B0 tMap;                     // 0x30

    void sub_000000014108D6B0(Registry_14108D6B0* pRegistry, unsigned int nTypeId, Shared_0000000140614050* pObject);
    __forceinline void Release(const Ref_14108D6B0<Shared_0000000140614050>& tObject)
    {
        Guard_14108D6B0 tGuard(&tLock);
        Map_14108D6B0::Iterator t;
        t.ppBuckets = tMap.ppBuckets;
        t.nBuckets = tMap.nBuckets;
        t.nBucket = tMap.nFirst;
        t.pNode = tMap.nFirst != tMap.nBuckets ? tMap.ppBuckets[tMap.nFirst] : nullptr;
        Name_14108D6B0 tName;
        for (; !t.AtEnd(); t.Next())
        {
            if (t.pNode->pObject == tObject.pShared)
            {
                tName.tText = t.pNode->tName.tText;
                --t.pNode->nUsers;
                break;
            }
        }
        if (!tName.Empty() && t.pNode->nUsers == 0)
            tMap.Remove(tName);
    }
};

// Gives up one use of an object of this kind, and forgets the object with its last user.
// 0x000000014108D6B0
void Objects_14108D6B0::sub_000000014108D6B0(Registry_14108D6B0* pRegistry, unsigned int nTypeId, Shared_0000000140614050* pObject)
{
    if (nTypeId == TypeId_14108D6B0())
        Release(pObject);
}
