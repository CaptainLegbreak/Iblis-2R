extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct CRITICAL_SECTION { void* a; long b; long c; void* d; void* e; unsigned long long f; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Guard
{
    CRITICAL_SECTION* p;
    Guard(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~Guard() { LeaveCriticalSection(p); }
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Target_141063760;
void sub_0000000141063760(Target_141063760* pTarget, int nOld, int nNew);   // 0x0000000141063760

struct CallbackList_14109A160
{
    char pad[0x18];
    void Call(void* pArgument);   // 0x000000014109A160
};

struct Entry_14109A050
{
    char pad00[0x20];
    Target_141063760* pTarget;              // 0x20
};

struct Watch_14109A050
{
    char pad00[0x10];
    int nStamp;                             // 0x10
    Entry_14109A050** ppEntries;            // 0x18
    unsigned int nEntries;                  // 0x20
    char pad24[0x60 - 0x24];
    CallbackList_14109A160 tBefore;         // 0x60
    CallbackList_14109A160 tAfter;          // 0x78
};

struct Node_14109A050
{
    char pad00[0x10];
    Node_14109A050* pNext;                  // 0x10
    char pad18[0x30 - 0x18];
    Watch_14109A050* pWatch;                // 0x30
};

struct Map_14109A050
{
    unsigned int nBuckets;                  // 0x30
    Node_14109A050** ppBuckets;             // 0x38
    unsigned int nFirst;                    // 0x40
};

struct Iterator_14109A050
{
    unsigned int nIndex;
    unsigned int nCount;
    Node_14109A050** ppBuckets;
    Node_14109A050* pNode;

    Iterator_14109A050(unsigned int nFirst, unsigned int nBuckets, Node_14109A050** ppTable)
        : nIndex(nFirst), nCount(nBuckets), ppBuckets(ppTable)
    {
        pNode = nIndex != nCount ? ppBuckets[nIndex] : 0;
    }
    bool Done() const { return nIndex == nCount && !pNode; }
    void Next()
    {
        Node_14109A050* pNext = pNode->pNext;
        pNode = pNext;
        if (pNext)
            return;
        do
        {
            if (++nIndex >= nCount)
            {
                nIndex = nCount;
                return;
            }
            pNode = ppBuckets[nIndex];
        } while (!pNode);
    }
};

struct Watcher_14109A050
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_14109A050 tMap;                     // 0x30
    void Update();
};

// Under the lock, brings every watch in the map up to the current stamp, with its before and after callbacks.
// 0x000000014109A050
void Watcher_14109A050::Update()
{
    int nStamp = g_0000000141F64F2C;
    Guard tGuard(&tLock);
    // non-original: uses that leave no code; they only weigh the values for the register allocator
    if ((int)(long long)(tMap.ppBuckets)) { _ReadWriteBarrier(); }
    for (Iterator_14109A050 it(tMap.nFirst, tMap.nBuckets, tMap.ppBuckets); !it.Done(); it.Next())
    {
        Watch_14109A050* pWatch = it.pNode->pWatch;
        if (pWatch)
        {
            pWatch->tBefore.Call(pWatch);
            if (nStamp != pWatch->nStamp)
            {
                for (unsigned int i = 0; i < pWatch->nEntries; ++i)
                    sub_0000000141063760(pWatch->ppEntries[i]->pTarget, pWatch->nStamp, nStamp);
                pWatch->nStamp = nStamp;
            }
            pWatch->tAfter.Call(pWatch);
        }
    }
}
