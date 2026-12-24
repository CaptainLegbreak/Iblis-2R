extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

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

// A shared text, after its count and length.
struct Text_140EB8D90 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140EB8D90(const Text_140EB8D90* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_140EB8D90(const Text_140EB8D90* p)
{
    const char* pText = Data_140EB8D90(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
struct Name_140EB8D90 : SharedRef_00000001405A5060
{
    Name_140EB8D90() { pShared = 0; }
    ~Name_140EB8D90() { if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) Delete_140EB8D90(pShared); }
    bool HasText() const { return HasText_140EB8D90((const Text_140EB8D90*)pShared); }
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

// The entry of a resource, or null for none.
__forceinline Node_140EB8D90* Find_140EB8D90(const Map_140EB8D90& tMap, const Resource_140EB8D90* pResource)
{
    for (Map_140EB8D90::Iterator it = tMap.Begin(); !it.AtEnd(); it.Next())
    {
        if (pResource == it.pNode->pResource)
            return it.pNode;
    }
    return nullptr;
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
        Node_140EB8D90* pNode = Find_140EB8D90(pThis->tEntries, tResource.pShared);
        if (pNode)
        {
            sub_00000001405AD780(&tName, pNode->pName);
            --pNode->nUses;
            if (tName.HasText() && pNode->nUses == 0)
                sub_0000000140EB97F0(&pThis->tEntries, &tName);
        }
    }
}
