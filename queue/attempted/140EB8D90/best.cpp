extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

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
extern int g_0000000141C43E60;   // 0x0000000141C43E60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

inline void Delete_140EB8D90(Shared_00000001405A5060* p)
{
    p->Destroy(0);
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// A shared string's body: the text follows it in place, or is pointed to when the length's top bit is set.
struct Text_140EB8D90 : Shared_00000001405A5060
{
    int nLength;                            // 0x10
    int nCapacity;                          // 0x14
    void* pUnknown18;                       // 0x18
    const char* pText;                      // 0x20

    const char* Get() const
    {
        const char* p = (const char*)&pText;
        if (nLength < 0)
            p = *(const char**)p;
        return p;
    }
};
struct Name_140EB8D90 : SharedRef_00000001405A5060
{
    Name_140EB8D90() { pShared = 0; }
    ~Name_140EB8D90() { if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) Delete_140EB8D90(pShared); }
    const char* Get() const { return pShared ? ((Text_140EB8D90*)pShared)->Get() : 0; }
    bool IsEmpty() const { const char* pText = Get(); return !pText || !*pText; }
};

struct Resource_140EB8D90 : Shared_00000001405A5060
{
};
struct ResourceRef_140EB8D90
{
    Resource_140EB8D90* pShared;
    ResourceRef_140EB8D90(Resource_140EB8D90* p) : pShared(p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~ResourceRef_140EB8D90() { if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) Delete_140EB8D90(pShared); }
};

struct Node_140EB8D90
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    Node_140EB8D90* pNext;                  // 0x10
    void* pUnknown18;                       // 0x18
    Shared_00000001405A5060* pName;         // 0x20
    unsigned int nHash;                     // 0x28
    Resource_140EB8D90* pResource;          // 0x30
    int nUses;                              // 0x38
};
struct Map_140EB8D90
{
    unsigned int nBuckets;                  // 0x00
    Node_140EB8D90** ppBuckets;             // 0x08
    unsigned int nFirst;                    // 0x10

    struct Iterator
    {
        Node_140EB8D90* pNode;
        Node_140EB8D90** ppBuckets;
        unsigned int nBucket;
        unsigned int nBuckets;

        Iterator(Node_140EB8D90** ppBuckets_, unsigned int nBuckets_, unsigned int nFirst)
            : ppBuckets(ppBuckets_), nBucket(nFirst), nBuckets(nBuckets_)
        {
            pNode = nBucket != nBuckets ? ppBuckets[nBucket] : 0;
        }
        void Next()
        {
            Node_140EB8D90* pNext = pNode->pNext;
            pNode = pNext;
            if (pNext) return;
            do
            {
                if (++nBucket >= nBuckets)
                {
                    nBucket = nBuckets;
                    break;
                }
                pNode = ppBuckets[nBucket];
            } while (!pNode);
        }
        bool AtEnd() const { return nBucket == nBuckets && !pNode; }
    };
    Iterator Begin() const { return Iterator(ppBuckets, nBuckets, nFirst); }
};
bool sub_0000000140EB97F0(Map_140EB8D90* pMap, const SharedRef_00000001405A5060* pName);   // 0x0000000140EB97F0

struct Lock_140EB8D90
{
    CRITICAL_SECTION* pLock;
    Lock_140EB8D90(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(p); }
    ~Lock_140EB8D90() { LeaveCriticalSection(pLock); }
};

struct Cache_140EB8D90
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_140EB8D90 tEntries;                 // 0x30

    void Drop(const ResourceRef_140EB8D90& tResource);
};

inline int TypeId_140EB8D90()
{
    int nTypeId = g_0000000141C43E60;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C43E60 < 0)
            g_0000000141C43E60 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
        nTypeId = g_0000000141C43E60;
    }
    return nTypeId;
}

// A resource of this cache's type was let go: finds its entry, and removes the entry when nothing uses it any more.
// 0x0000000140EB8D90
void sub_0000000140EB8D90(Cache_140EB8D90* pThis, void* pSource, int nTypeId, Resource_140EB8D90* pResource)
{
    if (nTypeId == TypeId_140EB8D90())
    {
        ResourceRef_140EB8D90 tResource(pResource);
        Lock_140EB8D90 tLock(&pThis->tLock);
        Name_140EB8D90 tName;
        for (Map_140EB8D90::Iterator it = pThis->tEntries.Begin(); !it.AtEnd(); it.Next())
        {
            if (tResource.pShared == it.pNode->pResource)
            {
                sub_00000001405AD780(&tName, it.pNode->pName);
                _ReadWriteBarrier(); --it.pNode->nUses; _ReadWriteBarrier();
                if (!tName.IsEmpty() && it.pNode->nUses == 0)
                    sub_0000000140EB97F0(&pThis->tEntries, &tName);
                break;
            }
        }
    }
}
