#include <cstring>
#include <xmmintrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_000000014002D200_ListNode
{
    sub_000000014002D200_ListNode* pNext;   // 0x00
    sub_000000014002D200_ListNode* pPrev;   // 0x08
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_000000014002D200_ListNode tFree;          // 0x18
    sub_000000014002D200_ListNode tUsed;          // 0x28
    void* aSlots[8];                              // 0x38
    void* pMemory;                                // 0x78
    int nUnknown80;                               // 0x80
    int nCount;                                   // 0x84
    long long nUnknown88;                         // 0x88
    int nUnknown90;                               // 0x90
    int nState;                                   // 0x94
    _RTL_SRWLOCK tLock;                           // 0x98
};

struct HashMap_1405A6720
{
    unsigned long long nBucketCount;    // 0x00
    void* pBuckets;                     // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

struct Obj140087810
{
    int n0;     // 0x00
    int n4;     // 0x04
};

struct InlineVector_1405A6720
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char unk0x18[0x20 - 0x18];
    char aInline[0x40][0x50];           // 0x20
};

struct ObjectPool_1405A6720
{
    _RTL_SRWLOCK tLock;                         // 0x00
    HashMap_1405A6720 tMap;                     // 0x08
    unsigned long long nCapacity;               // 0x28
    sub_0000000140B4D810_Object tPool;          // 0x30
};

struct Manager_1405A6720
{
    int nId;                                    // 0x000
    const void* pTable;                         // 0x008
    void* p10;                                  // 0x010
    void* p18;                                  // 0x018
    HashMap_1405A6720 aMaps[6];                 // 0x020
    Obj140087810 aSlots[11];                  // 0x0E0
    char unk0x138[0x150 - 0x138];
    InlineVector_1405A6720 tPending;            // 0x150
    ObjectPool_1405A6720 tSmallPool;            // 0x1570
    ObjectPool_1405A6720 tLargePool;            // 0x1640
    short nState;                               // 0x1710
    char unk0x1712[0x1720 - 0x1712];
    __m128 vVector;                             // 0x1720
    float fDistance;                            // 0x1730
    char unk0x1734[0x1740 - 0x1734];
    bool bActive;                               // 0x1740
};

Obj140087810* sub_0000000140087810(Obj140087810* pThis);   // 0x0000000140087810
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140B4DB50(sub_0000000140B4D810_Object* pPool, unsigned int nRequired);   // 0x0000000140B4DB50
// iblis: differs the pool is the block pool laid out by 0x000000014002D200, the same type as Pool_BC7EF0

extern const char g_000000014164FBB0[];   // 0x000000014164FBB0
extern Manager_1405A6720 g_0000000141EA9150;   // 0x0000000141EA9150

inline void InitHashMap_1405A6720(HashMap_1405A6720* pMap)
{
    pMap->nBucketCount = 8;
    pMap->nSize = 0;
    pMap->pBuckets = nullptr;
    pMap->fMaxLoadFactor = 1.0f;
}

__forceinline void InitObjectPool_1405A6720(ObjectPool_1405A6720* pThis, unsigned long long nCapacity, int nBlockSize, int nChunkSize, int nAlign)
{
    InitializeSRWLock(&pThis->tLock);
    InitHashMap_1405A6720(&pThis->tMap);
    pThis->nCapacity = nCapacity;

    sub_0000000140B4D810_Object* pPool = &pThis->tPool;
    pPool->pAllocator = sub_0000000140B3AC60();
    pPool->nBlockSize = nBlockSize;
    pPool->nChunkSize = nChunkSize;
    pPool->nAlign = nAlign;
    pPool->tFree.pNext = &pPool->tFree;
    pPool->tFree.pPrev = &pPool->tFree;
    pPool->tUsed.pNext = &pPool->tUsed;
    pPool->tUsed.pPrev = &pPool->tUsed;
    memset(pPool->aSlots, 0, sizeof(pPool->aSlots));
    pPool->pMemory = 0;
    pPool->nUnknown80 = 0;
    pPool->nCount = 0;
    pPool->nUnknown88 = 0;
    pPool->nUnknown90 = 0;
    pPool->nState = 1;
    InitializeSRWLock(&pPool->tLock);

    AcquireSRWLockExclusive(&pPool->tLock);
    sub_0000000140B4DB50(pPool, (unsigned int)nCapacity);
    ReleaseSRWLockExclusive(&pPool->tLock);
}

// Dynamic initializer of the global manager: six empty hash maps, eleven cleared slots, an empty inline vector,
// two object pools that reserve their first blocks, and the remaining state.
// 0x00000001405A6720
Manager_1405A6720* sub_00000001405A6720()
{
    Manager_1405A6720* pThis = &g_0000000141EA9150;

    pThis->p10 = nullptr;
    pThis->pTable = g_000000014164FBB0;
    pThis->p18 = nullptr;
    for (int i = 0; i < 6; ++i)
    {
        InitHashMap_1405A6720(&pThis->aMaps[i]);
    }
    for (int i = 0; i < 11; ++i)
    {
        sub_0000000140087810(&pThis->aSlots[i]);
    }

    pThis->tPending.pData = pThis->tPending.aInline;
    pThis->tPending.nSize = 0;
    pThis->tPending.nCapacity = 0x8000000000000040;

    InitObjectPool_1405A6720(&pThis->tSmallPool, 0x200, 0xE0, 0x100, 8);
    InitObjectPool_1405A6720(&pThis->tLargePool, 0x80, 0x2A0, 0x40, 0x10);

    pThis->nState = 0;
    pThis->vVector = _mm_setzero_ps();
    pThis->fDistance = 50.0f;
    pThis->bActive = false;
    pThis->nId = -1;
    return pThis;
}
