#include <string.h>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

typedef void* (*AllocHook_140F3C030)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F3C030 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407FD730(void* pThis);   // 0x00000001407FD730

extern const char g_00000001417AFDD0[];   // 0x00000001417AFDD0

struct Node_140F3C030
{
    char pad00[0x10];
    Node_140F3C030* pNext;                  // 0x10
    char pad18[0x08];
    unsigned long long nKey;                // 0x20
    char pad28[0x08];
    unsigned long long nValue;              // 0x30
};

// A chained hash table: bucket heads in one block.
struct Table_140F3C030
{
    unsigned int nBuckets;                  // 0x00
    Node_140F3C030** ppBuckets;             // 0x08
    unsigned int nCapacity;                 // 0x10
    unsigned int nCount;                    // 0x14

    Table_140F3C030() : nBuckets(0), ppBuckets(nullptr), nCapacity(0), nCount(0) {}
    explicit Table_140F3C030(unsigned int nNew)
    {
        nBuckets = nNew;
        ppBuckets = nullptr;
        nCapacity = 0;
        nCount = 0;
        void* pMemory;
        if (g_0000000141DE7268)
            pMemory = g_0000000141DE7268(nNew * sizeof(Node_140F3C030*), 8, 0);
        else
            pMemory = sub_00000001407E2F70(nNew * sizeof(Node_140F3C030*), 8, 0);
        ppBuckets = (Node_140F3C030**)pMemory;
        if (pMemory)
        {
            memset(pMemory, 0, nNew * sizeof(Node_140F3C030*));
            nCapacity = nNew;
        }
        else
        {
            nBuckets = 0;
        }
    }
    ~Table_140F3C030()
    {
        sub_00000001407FD730(this);
        if (ppBuckets)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(ppBuckets, 0);
            else
                sub_00000001407E3030(ppBuckets, 0);
        }
    }

    void Insert(const unsigned long long* pKey, const unsigned long long* pValue);   // 0x0000000140F3DD50

    void Swap(Table_140F3C030& t)
    {
        unsigned int n = t.nBuckets;
        Node_140F3C030** pp = t.ppBuckets;
        unsigned int c = t.nCapacity;
        unsigned int k = t.nCount;
        t.nBuckets = nBuckets;
        t.ppBuckets = ppBuckets;
        t.nCapacity = nCapacity;
        t.nCount = nCount;
        nBuckets = n;
        ppBuckets = pp;
        nCapacity = c;
        nCount = k;
    }

    void Rehash(unsigned int nNew)
    {
        Table_140F3C030 tNew(nNew);
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_140F3C030* p = ppBuckets[i]; p; p = p->pNext)
                tNew.Insert(&p->nKey, &p->nValue);
        }
        Swap(tNew);
    }
};

struct Lock_140F3C030
{
    CRITICAL_SECTION tSection;

    Lock_140F3C030() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};

struct RegistryBase_140F3C030
{
    const void* pVtbl;                      // 0x00

    RegistryBase_140F3C030() : pVtbl(g_00000001417AFDD0) {}
};

struct Registry_140F3C030 : RegistryBase_140F3C030
{
    Lock_140F3C030 tLock;                   // 0x08
    Table_140F3C030 tTable;                 // 0x30

    Registry_140F3C030();
};

// 0x0000000140F3C030
Registry_140F3C030::Registry_140F3C030()
{
    tTable.Rehash(0x200);
}
