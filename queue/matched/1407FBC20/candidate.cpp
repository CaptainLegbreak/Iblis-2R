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

struct Shared_1407FBBB0
{
    void* pVtbl;                // 0x00
    long volatile nRefs;        // 0x08
};

struct Array_1407FBBB0
{
    Shared_1407FBBB0** pData;   // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nCapacity;     // 0x0C
};

bool sub_00000001407FC2B0(Array_1407FBBB0* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0
// iblis: differs the array is this unit's Array_1407FBBB0, same layout

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Ref_1407FBBB0
{
    Shared_1407FBBB0* pShared;
    Ref_1407FBBB0(const Ref_1407FBBB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// Map visitor: appends a reference to each value to the array and returns false so the walk goes on.
// 0x00000001407FBBB0
inline bool sub_00000001407FBBB0(Array_1407FBBB0* pArray, const Ref_1407FBBB0* pValue, const void* pKey)
{
    unsigned int nCount = pArray->nCount;
    if (nCount < pArray->nCapacity || sub_00000001407FC2B0(pArray, nCount + 1))
    {
        Shared_1407FBBB0** pSlot = &pArray->pData[nCount];
        pArray->nCount = nCount + 1;
        new (pSlot) Ref_1407FBBB0(*pValue);
    }
    return false;
}

struct Node_1407FBC20
{
    char pad00[0x10];
    Node_1407FBC20* pNext;              // 0x10
    char pad18[0x18];
    Ref_1407FBBB0 tValue;               // 0x30
};

struct Map_1407FBC20
{
    char pad00[0x10];
    unsigned int nBuckets;              // 0x10
    char pad14[4];
    Node_1407FBC20** ppBuckets;         // 0x18
    unsigned int nFirst;                // 0x20, first bucket that holds a node
    char pad24[4];
    _RTL_CRITICAL_SECTION tLock;        // 0x28

};

struct Guard_1407FBC20
{
    _RTL_CRITICAL_SECTION& tLock;
    Guard_1407FBC20(_RTL_CRITICAL_SECTION& t) : tLock(t) { EnterCriticalSection(&tLock); }
    ~Guard_1407FBC20() { LeaveCriticalSection(&tLock); }
};

// Under the map's lock, appends a reference to every value in the map to the array.
// 0x00000001407FBC20
void sub_00000001407FBC20(Map_1407FBC20* pMap, Array_1407FBBB0* pArray)
{
    {
        Guard_1407FBC20 tGuard(pMap->tLock);
        unsigned int nBucket = pMap->nFirst;
        unsigned int nBuckets = pMap->nBuckets;
        if (nBucket != nBuckets)
        {
            Node_1407FBC20** ppBuckets = pMap->ppBuckets;
            Node_1407FBC20* pNode = ppBuckets[nBucket];
            while (pNode)
            {
                if (sub_00000001407FBBB0(pArray, &pNode->tValue, pNode)) break;
                Node_1407FBC20* pNext = pNode->pNext;
                pNode = pNext;
                if (pNext <= (Node_1407FBC20*)0)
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
