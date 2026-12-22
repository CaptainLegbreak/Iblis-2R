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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D33080;   // 0x0000000141D33080

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

inline void Delete_140F3D0C0(Shared_0000000140614050* p)
{
    p->Destroy(0);
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// A shared string's body: the text follows it in place, or is pointed to when the length's top bit is set.
struct Text_140F3D0C0 : Shared_0000000140614050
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
struct Name_140F3D0C0 : SharedRef_0000000140614050
{
    Name_140F3D0C0() { pShared = 0; }
    ~Name_140F3D0C0() { if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) Delete_140F3D0C0(pShared); }
    const char* Get() const { return pShared ? ((Text_140F3D0C0*)pShared)->Get() : 0; }
    bool IsEmpty() const { const char* pText = Get(); return !pText || !*pText; }
};

struct Resource_140F3D0C0 : Shared_0000000140614050
{
};
struct ResourceRef_140F3D0C0
{
    Resource_140F3D0C0* pShared;
    ResourceRef_140F3D0C0(Resource_140F3D0C0* p) : pShared(p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~ResourceRef_140F3D0C0() { if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) Delete_140F3D0C0(pShared); }
};

struct Node_140F3D0C0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    Node_140F3D0C0* pNext;                  // 0x10
    void* pUnknown18;                       // 0x18
    Shared_0000000140614050* pName;         // 0x20
    unsigned int nHash;                     // 0x28
    Resource_140F3D0C0* pResource;          // 0x30
    int nUses;                              // 0x38
};
struct Map_140F3D0C0
{
    unsigned int nBuckets;                  // 0x00
    Node_140F3D0C0** ppBuckets;             // 0x08
    unsigned int nFirst;                    // 0x10

    struct Iterator
    {
        Node_140F3D0C0* pNode;
        Node_140F3D0C0** ppBuckets;
        unsigned int nBucket;
        unsigned int nBuckets;

        Iterator(Node_140F3D0C0** ppBuckets_, unsigned int nBuckets_, unsigned int nFirst)
            : ppBuckets(ppBuckets_), nBucket(nFirst), nBuckets(nBuckets_)
        {
            pNode = nBucket != nBuckets ? ppBuckets[nBucket] : 0;
        }
        void Next()
        {
            Node_140F3D0C0* pNext = pNode->pNext;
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
bool sub_0000000140F3DB20(Map_140F3D0C0* pMap, const SharedRef_0000000140614050* pName);   // 0x0000000140F3DB20

struct Lock_140F3D0C0
{
    CRITICAL_SECTION* pLock;
    Lock_140F3D0C0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(p); }
    ~Lock_140F3D0C0() { LeaveCriticalSection(pLock); }
};

struct Cache_140F3D0C0
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_140F3D0C0 tEntries;                 // 0x30

    void Drop(const ResourceRef_140F3D0C0& tResource);
};

inline int TypeId_140F3D0C0()
{
    int nTypeId = g_0000000141D33080;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D33080 < 0)
            g_0000000141D33080 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
        nTypeId = g_0000000141D33080;
    }
    return nTypeId;
}

// A resource of this cache's type was let go: finds its entry, and removes the entry when nothing uses it any more.
// 0x0000000140F3D0C0
void sub_0000000140F3D0C0(Cache_140F3D0C0* pThis, void* pSource, int nTypeId, Resource_140F3D0C0* pResource)
{
    if (nTypeId == TypeId_140F3D0C0())
    {
        ResourceRef_140F3D0C0 tResource(pResource);
        Lock_140F3D0C0 tLock(&pThis->tLock);
        Name_140F3D0C0 tName;
        for (Map_140F3D0C0::Iterator it = pThis->tEntries.Begin(); !it.AtEnd(); it.Next())
        {
            if (tResource.pShared == it.pNode->pResource)
            {
                sub_000000014061D0E0(&tName, it.pNode->pName);
                _ReadWriteBarrier(); --it.pNode->nUses; _ReadWriteBarrier();
                if (!tName.IsEmpty() && it.pNode->nUses == 0)
                    sub_0000000140F3DB20(&pThis->tEntries, &tName);
                break;
            }
        }
    }
}
