// Opens a resource and allocates a buffer of its size, counting the size against the manager's budget: over budget
// or out of memory, it evicts the oldest cached entry and tries again, or, with nothing left to evict, waits 5 ms
// (ten times at most). On success the buffer and its size go to the output; on failure the size is uncounted.
#include <intrin.h>
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
inline IAllocator* GetAllocator() { IAllocator* p = g_0000000141F2E780; if (!p) { g_0000000141F2E6B8.pVtbl = g_0000000141788AB8; p = (IAllocator*)&g_0000000141F2E6B8; g_0000000141F2E780 = p; } return p; }

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct Resource_1407BAEC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual long long GetSize();
};
Resource_1407BAEC0* sub_00000001407C3200(const void* pArg);   // 0x00000001407C3200
// iblis: differs the resource it opens is used here

struct Map_1407BBE10;
unsigned long long sub_00000001407BBE10(Map_1407BBE10* pMap, const unsigned int& rKey);   // 0x00000001407BBE10
struct Node_1407BBEB0
{
    char pad00[0x10];
    unsigned int nKey;                      // 0x10
};
void sub_000000014064F130(Node_1407BBEB0** ppHead, Node_1407BBEB0* pNode);   // 0x000000014064F130

struct Buffer_1407BAEC0
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
};

struct Manager_1407BAEC0
{
    char pad000[0x48];
    char tLock[0x38];                       // 0x048
    char tMap[0x10];                        // 0x080
    void* p090;                             // 0x090
    char pad098[8];
    Node_1407BBEB0* pOldest;                // 0x0A0
    char pad0A8[0x168 - 0xA8];
    volatile unsigned long long nUsed;      // 0x168
    char pad170[8];
    unsigned long long nBudget;             // 0x178

    bool Load(Buffer_1407BAEC0* pOut, const void* pKey, Resource_1407BAEC0** ppResource);
};

// 0x00000001407BAEC0
bool Manager_1407BAEC0::Load(Buffer_1407BAEC0* pOut, const void* pKey, Resource_1407BAEC0** ppResource)
{
    Resource_1407BAEC0* pResource = sub_00000001407C3200(pKey);
    *ppResource = pResource;
    if (pResource)
    {
        const long long nSize = pResource->GetSize();
        _InterlockedExchangeAdd64((volatile long long*)&nUsed, nSize);
        struct Guard { volatile unsigned long long* p; long long n; bool bKeep; ~Guard() { if (!bKeep) _InterlockedExchangeAdd64((volatile long long*)p, -n); } } tGuard = { &nUsed, nSize, false };
        void* pData = nullptr;
        int nTries = 10;
        do
        {
            if (pData)
                break;
            bool bRetry = nUsed > nBudget;
            if (!bRetry)
            {
                pData = GetAllocator()->Alloc(nSize ? nSize : 1, 16);
                bRetry = pData == nullptr;
            }
            if (bRetry)
            {
                EnterCriticalSection(tLock);
                if (!p090)
                {
                    LeaveCriticalSection(tLock);
                    if (!nTries)
                        return false;
                    --nTries;
                    Sleep(5);
                }
                else
                {
                    sub_00000001407BBE10((Map_1407BBE10*)tMap, pOldest->nKey);
                    sub_000000014064F130(&pOldest, pOldest);
                    LeaveCriticalSection(tLock);
                }
            }
        } while (nTries >= 0);
        if (pData)
        {
            tGuard.bKeep = true;
            pOut->pData = pData;
            pOut->nSize = nSize;
            return true;
        }
    }
    return false;
}
