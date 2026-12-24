extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Shared_14078AA90
{
    void* pVtbl;                // 0x00
    long volatile nRefs;        // 0x08
};

struct Array_14078AA90
{
    Shared_14078AA90** pData;   // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nCapacity;     // 0x0C
};

bool sub_000000014078B190(Array_14078AA90* pArray, unsigned int nNewCapacity);   // 0x000000014078B190
// iblis: differs the array is this unit's Array_14078AA90, same layout

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Ref_14078AA90
{
    Shared_14078AA90* pShared;
    Ref_14078AA90(const Ref_14078AA90& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// Map visitor: appends a reference to each value to the array and returns false so the walk goes on.
// 0x000000014078AA90
inline bool sub_000000014078AA90(Array_14078AA90* pArray, const Ref_14078AA90* pValue, const void* pKey)
{
    unsigned int nCount = pArray->nCount;
    if (nCount < pArray->nCapacity || sub_000000014078B190(pArray, nCount + 1))
    {
        Shared_14078AA90** pSlot = &pArray->pData[nCount];
        pArray->nCount = nCount + 1;
        new (pSlot) Ref_14078AA90(*pValue);
    }
    return false;
}

struct Node_14078AB00
{
    char pad00[0x10];
    Node_14078AB00* pNext;              // 0x10
    char pad18[0x18];
    Ref_14078AA90 tValue;               // 0x30
};

struct Map_14078AB00
{
    char pad00[0x10];
    unsigned int nBuckets;              // 0x10
    char pad14[4];
    Node_14078AB00** ppBuckets;         // 0x18
    unsigned int nFirst;                // 0x20, first bucket that holds a node
    char pad24[4];
    _RTL_CRITICAL_SECTION tLock;        // 0x28

};

struct Guard_14078AB00
{
    _RTL_CRITICAL_SECTION& tLock;
    Guard_14078AB00(_RTL_CRITICAL_SECTION& t) : tLock(t) { EnterCriticalSection(&tLock); }
    ~Guard_14078AB00() { LeaveCriticalSection(&tLock); }
};

// Under the map's lock, appends a reference to every value in the map to the array.
// 0x000000014078AB00
void sub_000000014078AB00(Map_14078AB00* pMap, Array_14078AA90* pArray)
{
    {
        Guard_14078AB00 tGuard(pMap->tLock);
        unsigned int nBucket = pMap->nFirst;
        unsigned int nBuckets = pMap->nBuckets;
        if (nBucket != nBuckets)
        {
            Node_14078AB00** ppBuckets = pMap->ppBuckets;
            Node_14078AB00* pNode = ppBuckets[nBucket];
            while (pNode)
            {
                if (sub_000000014078AA90(pArray, &pNode->tValue, pNode)) break;
                Node_14078AB00* pNext = pNode->pNext;
                pNode = pNext;
                if (pNext <= (Node_14078AB00*)0)
                {
                    do
                    {
                        if (++nBucket >= nBuckets) { nBucket = nBuckets; break; }
                        pNode = ppBuckets[nBucket];
                    } while (!pNode);
                }
            }
        }
    }
}
