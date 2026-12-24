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

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Target_140FDF490;
void sub_0000000140FDF490(Target_140FDF490* pTarget, int nOld, int nNew);   // 0x0000000140FDF490

struct CallbackList_141015E90
{
    char pad[0x18];
    void Call(void* pArgument);   // 0x0000000141015E90
};

struct Entry_141015D80
{
    char pad00[0x20];
    Target_140FDF490* pTarget;              // 0x20
};

struct Watch_141015D80
{
    char pad00[0x10];
    int nStamp;                             // 0x10
    Entry_141015D80** ppEntries;            // 0x18
    unsigned int nEntries;                  // 0x20
    char pad24[0x60 - 0x24];
    CallbackList_141015E90 tBefore;         // 0x60
    CallbackList_141015E90 tAfter;          // 0x78
};

struct Node_141015D80
{
    char pad00[0x10];
    Node_141015D80* pNext;                  // 0x10
    char pad18[0x30 - 0x18];
    Watch_141015D80* pWatch;                // 0x30
};

struct Map_141015D80
{
    unsigned int nBuckets;                  // 0x30
    Node_141015D80** ppBuckets;             // 0x38
    unsigned int nFirst;                    // 0x40
};

struct Iterator_141015D80
{
    unsigned int nIndex;
    unsigned int nCount;
    Node_141015D80** ppBuckets;
    Node_141015D80* pNode;

    Iterator_141015D80(unsigned int nFirst, unsigned int nBuckets, Node_141015D80** ppTable)
        : nIndex(nFirst), nCount(nBuckets), ppBuckets(ppTable)
    {
        pNode = nIndex != nCount ? ppBuckets[nIndex] : 0;
    }
    bool Done() const { return nIndex == nCount && !pNode; }
    void Next()
    {
        Node_141015D80* pNext = pNode->pNext;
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

struct Watcher_141015D80
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Map_141015D80 tMap;                     // 0x30
    void Update();
};

// Under the lock, brings every watch in the map up to the current stamp, with its before and after callbacks.
// 0x0000000141015D80
void Watcher_141015D80::Update()
{
    int nStamp = g_0000000141E75CBC;
    Guard tGuard(&tLock);
    // non-original: uses that leave no code; they only weigh the values for the register allocator
    if ((int)(long long)(tMap.ppBuckets)) { _ReadWriteBarrier(); }
    for (Iterator_141015D80 it(tMap.nFirst, tMap.nBuckets, tMap.ppBuckets); !it.Done(); it.Next())
    {
        Watch_141015D80* pWatch = it.pNode->pWatch;
        if (pWatch)
        {
            pWatch->tBefore.Call(pWatch);
            if (nStamp != pWatch->nStamp)
            {
                for (unsigned int i = 0; i < pWatch->nEntries; ++i)
                    sub_0000000140FDF490(pWatch->ppEntries[i]->pTarget, pWatch->nStamp, nStamp);
                pWatch->nStamp = nStamp;
            }
            pWatch->tAfter.Call(pWatch);
        }
    }
}
