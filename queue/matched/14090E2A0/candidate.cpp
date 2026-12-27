// Drops one reference to a node of the shared pool. The last one hands the node's run to the registry, takes the node's
// key out of the global sorted table (data 0x141D60600, size 0x141D60608), destroys its two arrays and gives
// it back to the pool.
#include <atomic>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_14090F130
{
    unsigned long long nFirst;              // 0x00
    unsigned long long nSecond;             // 0x08
};

struct Object_14090F050;
struct PtrArray_14090F050
{
    Object_14090F050** pData;                     // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};
struct Object_14090F0C0;
struct PtrArray_14090F0C0
{
    Object_14090F0C0** pData;                     // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Node_14090E2A0
{
    std::atomic<void*> pRun;                // 0x00
    unsigned long long nKey;                // 0x08
    char _unk0x10[0x20];
    PtrArray_14090F0C0 tFirst;              // 0x30
    char _unk0x48[0x80];
    PtrArray_14090F050 tSecond;             // 0xC8
    char _unk0xE0[0x80];
    std::atomic<int> nRefs;                 // 0x160
};

struct Registry_1409A3300;
struct sub_0000000140B4D810_Object;
extern _RTL_SRWLOCK g_0000000141D60558;     // 0x0000000141D60558
// iblis: differs the same objects under the type names this unit uses
extern sub_0000000140B4D810_Object g_0000000141D60560;   // 0x0000000141D60560
extern _RTL_SRWLOCK g_0000000141D605F8;     // 0x0000000141D605F8
extern void* g_0000000141D60600;           // 0x0000000141D60600
extern unsigned long long g_0000000141D60608;   // 0x0000000141D60608
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818

void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
void sub_000000014090F050(PtrArray_14090F050* pArray);   // 0x000000014090F050
void sub_000000014090F0C0(PtrArray_14090F0C0* pArray);   // 0x000000014090F0C0
void sub_0000000140B4DDE0(sub_0000000140B4D810_Object* pPool, void* pItem);   // 0x0000000140B4DDE0
// iblis: differs the same objects under the type names this unit uses

inline Entry_14090F130* Begin_14090EF30() { return (Entry_14090F130*)g_0000000141D60600; }
inline Entry_14090F130* End_14090EF30() { return Begin_14090EF30() + g_0000000141D60608; }

inline Entry_14090F130* LowerBound_14090EF30(Entry_14090F130* pFirst, Entry_14090F130* pLast, const unsigned long long& nKey)
{
    while (pFirst != pLast)
    {
        Entry_14090F130* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nFirst < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

inline void Erase_14090E2A0(const unsigned long long& nKey)
{
    Entry_14090F130* pEnd = End_14090EF30();
    Entry_14090F130* pFound = LowerBound_14090EF30(Begin_14090EF30(), End_14090EF30(), nKey);
    if (pFound != pEnd && !(nKey < pFound->nFirst))
    {
        for (Entry_14090F130* pNext = pFound + 1; pNext != pEnd; ++pNext)
        {
            pNext[-1].nFirst = pNext->nFirst;
            pNext[-1].nSecond = pNext->nSecond;
        }
        --g_0000000141D60608;
    }
}

inline void Destroy_14090E2A0(Node_14090E2A0* pNode)
{
    if (pNode)
    {
        sub_000000014090F050(&pNode->tSecond);
        sub_000000014090F0C0(&pNode->tFirst);
        AcquireSRWLockExclusive(&g_0000000141D605F8);
        sub_0000000140B4DDE0(&g_0000000141D60560, pNode);
        ReleaseSRWLockExclusive(&g_0000000141D605F8);
    }
}

// 0x000000014090E2A0
void sub_000000014090E2A0(Node_14090E2A0* pNode)
{
    AcquireSRWLockExclusive(&g_0000000141D60558);
    if (pNode->nRefs.fetch_sub(1) == 1)
    {
        sub_00000001409A3300(&g_0000000141C1D818, 11, pNode->pRun.exchange(nullptr));
        Erase_14090E2A0(pNode->nKey);
        Destroy_14090E2A0(pNode);
    }
    ReleaseSRWLockExclusive(&g_0000000141D60558);
}
