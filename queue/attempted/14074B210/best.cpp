// Opens a resource and allocates a buffer of its size, counting the size against the manager's budget: over budget
// or out of memory, it evicts the oldest cached entry and tries again, or, with nothing left to evict, waits 5 ms
// (ten times at most). On success the buffer and its size go to the output; on failure the size is uncounted.
#include <intrin.h>
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
inline IAllocator* GetAllocator() { IAllocator* p = g_0000000141E3F510; if (!p) { g_0000000141E3F448.pVtbl = g_000000014169B820; p = (IAllocator*)&g_0000000141E3F448; g_0000000141E3F510 = p; } return p; }

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct Resource_14074B210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual long long GetSize();
};
Resource_14074B210* sub_0000000140752630(const void* pArg);   // 0x0000000140752630
// iblis: differs the resource it opens is used here

struct Map_14074BFF0;
unsigned long long sub_000000014074BFF0(Map_14074BFF0* pMap, const unsigned int& rKey);   // 0x000000014074BFF0
struct Node_14074C090
{
    char pad00[0x10];
    unsigned int nKey;                      // 0x10
};
void sub_00000001405DF810(Node_14074C090** ppHead, Node_14074C090* pNode);   // 0x00000001405DF810

struct Buffer_14074B210
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
};

struct Manager_14074B210
{
    char pad000[0x48];
    char tLock[0x38];                       // 0x048
    char tMap[0x10];                        // 0x080
    void* p090;                             // 0x090
    char pad098[8];
    Node_14074C090* pOldest;                // 0x0A0
    char pad0A8[0x168 - 0xA8];
    volatile unsigned long long nUsed;      // 0x168
    char pad170[8];
    unsigned long long nBudget;             // 0x178

    bool Load(Buffer_14074B210* pOut, const void* pKey, Resource_14074B210** ppResource);
};

// 0x000000014074B210
bool Manager_14074B210::Load(Buffer_14074B210* pOut, const void* pKey, Resource_14074B210** ppResource)
{
    Resource_14074B210* pResource = sub_0000000140752630(pKey);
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
                    sub_000000014074BFF0((Map_14074BFF0*)tMap, pOldest->nKey);
                    sub_00000001405DF810(&pOldest, pOldest);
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
