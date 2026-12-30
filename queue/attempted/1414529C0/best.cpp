// iblis: std:c++17
#include <iso646.h>
#include <new>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK_STUB* pLock);   // 0x000000014154E540
int sub_000000014144F570();   // 0x000000014144F570

struct RefCount_14145B0A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct Handle_14145B0A0
{
    void* pObject;                          // 0x00
    RefCount_14145B0A0* pControl;           // 0x08

    Handle_14145B0A0(const Handle_14145B0A0& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (RefCount_14145B0A0* pRep = pControl)
        {
            long nCount = pRep->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    break;
                nCount = nOld;
            }
        }
    }
};
struct Node_14145B0A0;
struct sub_0000000141455050
{
    Node_14145B0A0* pRoot;                  // 0x00
    Node_14145B0A0* pLeftmost;              // 0x08
    Node_14145B0A0* pRightmost;             // 0x10
    char nUnknown18;                        // 0x18
    unsigned long long nCount;              // 0x20

    sub_0000000141455050(const sub_0000000141455050& tOther);   // 0x0000000141455050
};
struct Options_1414529C0
{
    unsigned int nGranularity;              // 0x00: in seconds, a multiple of 15
    int nMaxCount;                          // 0x04
    bool bKeepIdle;                         // 0x08
    unsigned long long nIdleSeconds;        // 0x10
    sub_0000000141455050 tHandlers;         // 0x18

    static bool AtLeast(int n, int nLeast) { return n >= nLeast; }
    static bool Positive(int n) { return n > 0; }
    static bool InRange(long long n) { return n >= 10; }
    __forceinline bool IsIdleValid() const { return !bKeepIdle or (nIdleSeconds >= nGranularity * 2 && nIdleSeconds >= 30); }
    __forceinline bool IsCountValid() const
    {
        if (nMaxCount <= 0)
            return false;
        const int& r = nMaxCount;
        return r >= 10;
    }
    __forceinline bool IsValid() const
    {
        return nGranularity != 0 && nGranularity % 15 == 0 && nGranularity >= 15 && IsCountValid() && IsIdleValid();
    }
};
struct Map_141454D20
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Map_141454D20() : nBuckets(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};
struct Lockable_1414529C0
{
    _RTL_SRWLOCK_STUB tLock;                // 0x00

    __forceinline Lockable_1414529C0() { InitializeSRWLock(&tLock); }
};
__forceinline void Log_1414529C0()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
struct Cache_141454520
{
    virtual void Slot0();
    Options_1414529C0 tOptions;             // 0x08
    Handle_14145B0A0 tClock;                // 0x48
    char pad58[8];
    bool b60;                               // 0x60
    Lockable_1414529C0 tLock;               // 0x68
    Map_141454D20 tMap;                     // 0x70
    Map_141454D20 tOther;                   // 0x90

    __forceinline void Correct()
    {
        if (tOptions.nGranularity == 0)
        {
            Log_1414529C0();
            tOptions.nGranularity = 60;
        }
        else if (tOptions.nGranularity % 15 != 0)
        {
            const unsigned int nWhole = tOptions.nGranularity - tOptions.nGranularity % 15;
            tOptions.nGranularity = nWhole < 15 ? 15 : nWhole;
            Log_1414529C0();
        }
        if (tOptions.nGranularity < 15)
        {
            Log_1414529C0();
            tOptions.nGranularity = 15;
        }
        if (tOptions.nMaxCount <= 0)
        {
            Log_1414529C0();
            tOptions.nMaxCount = 100;
        }
        else if (tOptions.nMaxCount < 10)
        {
            Log_1414529C0();
            tOptions.nMaxCount = 10;
        }
        if (tOptions.bKeepIdle && tOptions.nIdleSeconds < tOptions.nGranularity * 2)
        {
            tOptions.nIdleSeconds = tOptions.nGranularity * 2;
            Log_1414529C0();
        }
    }
    __forceinline void CorrectGranularity()
    {
        if (tOptions.nGranularity == 0)
        {
            Log_1414529C0();
            tOptions.nGranularity = 60;
        }
        else if (tOptions.nGranularity % 15 != 0)
        {
            const unsigned int nWhole = tOptions.nGranularity - tOptions.nGranularity % 15;
            tOptions.nGranularity = nWhole < 15 ? 15 : nWhole;
            Log_1414529C0();
        }
    }
    Cache_141454520(const Handle_14145B0A0& tClockIn, const Options_1414529C0& tOptionsIn);
};
extern const char g_0000000141730820[];   // 0x0000000141730820

// Keeps the options, corrected where they don't fit, and starts with no metrics.
// 0x00000001414529C0
Cache_141454520::Cache_141454520(const Handle_14145B0A0& tClockIn, const Options_1414529C0& tOptionsIn)
    : tOptions(tOptionsIn), tClock(tClockIn), b60(false)
{
    if (!tOptions.IsValid())
        Correct();
}
