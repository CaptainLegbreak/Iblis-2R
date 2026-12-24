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
extern CRITICAL_SECTION g_0000000141DCBDF0;   // 0x0000000141DCBDF0
extern int g_0000000141CFAE94;   // 0x0000000141CFAE94
extern int g_0000000141C48D40;   // 0x0000000141C48D40

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EFF640(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    // Whether that was the last reference.
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
    __forceinline void Kill()
    {
        Destroy(0);
        Free_140EFF640(this);
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

__forceinline void Kill(Shared_00000001405A5060* p) { p->Destroy(0); Free_140EFF640(p); }

// Holds a counted object.
template <class T>
struct Ref_140EFF640
{
    T* pShared;                             // 0x00

    __forceinline Ref_140EFF640() : pShared(nullptr) {}
    __forceinline Ref_140EFF640(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140EFF640()
    {
        if (pShared && pShared->Drop())
        {
            T* const p = pShared;
            p->Destroy(0);
            Free_140EFF640(p);
        }
    }
    __forceinline void operator=(const Ref_140EFF640& t) { sub_00000001405AD780((SharedRef_00000001405A5060*)this, t.pShared); }
};

// The characters of a shared text.
struct Text_140EFF640 : Shared_00000001405A5060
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
struct Name_140EFF640
{
    Ref_140EFF640<Text_140EFF640> tText;    // 0x00

    __forceinline const char* Data() const { return tText.pShared ? tText.pShared->Data() : nullptr; }
    __forceinline bool Empty() const { const char* const sz = Data(); return !(sz && *sz); }
};

// A named object with the number of its users.
struct Node_140EFF640 : Shared_00000001405A5060
{
    Node_140EFF640* pNext;                  // 0x10
    void* p18;                              // 0x18
    Name_140EFF640 tName;                   // 0x20
    unsigned int nHash;                     // 0x28
    Shared_00000001405A5060* pObject;       // 0x30
    int nUsers;                             // 0x38
};
struct EntryMap_140EB97F0;
struct Text_140774530;
bool sub_0000000140EB97F0(EntryMap_140EB97F0* pMap, const Text_140774530& tName);   // 0x0000000140EB97F0

struct Map_140EFF640
{
    unsigned int nBuckets;                  // 0x00
    Node_140EFF640** ppBuckets;             // 0x08
    unsigned int nFirst;                    // 0x10
    unsigned int nCount;                    // 0x14

    struct Iterator
    {
        Node_140EFF640** ppBuckets;
        unsigned int nBuckets;
        unsigned int nBucket;
        Node_140EFF640* pNode;

        __forceinline bool AtEnd() const { return nBucket == nBuckets && !pNode; }
        __forceinline void Next()
        {
            Node_140EFF640* const p = pNode->pNext;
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
    __forceinline bool Remove(const Name_140EFF640& tName) { return sub_0000000140EB97F0((EntryMap_140EB97F0*)this, (const Text_140774530&)tName); }
};

struct Guard_140EFF640
{
    CRITICAL_SECTION* pLock;

    __forceinline explicit Guard_140EFF640(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_140EFF640() { LeaveCriticalSection(pLock); }
};

// The number of this kind of object, given out on first use.
static __forceinline unsigned int TypeId_140EFF640()
{
    if (g_0000000141C48D40 < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C48D40 < 0)
            g_0000000141C48D40 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
    }
    return g_0000000141C48D40;
}

struct ObjectRef_140EFF640
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline ObjectRef_140EFF640(Shared_00000001405A5060* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ObjectRef_140EFF640(const ObjectRef_140EFF640& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~ObjectRef_140EFF640()
    {
        Shared_00000001405A5060* const p = pShared;
        if (p && p->Drop())
        {
            p->Destroy(0);
            Free_140EFF640(p);
        }
    }
};

struct Registry_140EFF640;
// The named objects of one kind.
struct Objects_140EFF640
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_140EFF640 tMap;                     // 0x30

    void sub_0000000140EFF640(Registry_140EFF640* pRegistry, unsigned int nTypeId, Shared_00000001405A5060* pObject);
    __forceinline void Release(const Ref_140EFF640<Shared_00000001405A5060>& tObject)
    {
        Guard_140EFF640 tGuard(&tLock);
        Map_140EFF640::Iterator t;
        t.ppBuckets = tMap.ppBuckets;
        t.nBuckets = tMap.nBuckets;
        t.nBucket = tMap.nFirst;
        t.pNode = tMap.nFirst != tMap.nBuckets ? tMap.ppBuckets[tMap.nFirst] : nullptr;
        Name_140EFF640 tName;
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
// 0x0000000140EFF640
void Objects_140EFF640::sub_0000000140EFF640(Registry_140EFF640* pRegistry, unsigned int nTypeId, Shared_00000001405A5060* pObject)
{
    if (nTypeId == TypeId_140EFF640())
        Release(pObject);
}
