// iblis: std:c++17
#include <atomic>
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pSection);
struct Pool140C0AF10;
void sub_0000000140C0AF10(Pool140C0AF10* pThis);   // 0x0000000140C0AF10
struct Queue_1346940;
void sub_0000000141346740(Queue_1346940* self);   // 0x0000000141346740
struct Queue_141346BB0;
void sub_0000000141346BB0(Queue_141346BB0* pThis);   // 0x0000000141346BB0
struct Owner_14134A530;
struct Node_14134A530;
void sub_000000014134A530(Owner_14134A530* pThis, Node_14134A530* pNode);   // 0x000000014134A530
extern char g_00000001417F9D50[];   // 0x00000001417F9D50
extern char g_0000000141755610[];   // 0x0000000141755610
struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
struct Uses
{
    Counts* pCounts;                        // 0x00

    __forceinline ~Uses()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Weaks
{
    Counts* pCounts;                        // 0x00

    __forceinline ~Weaks()
    {
        Counts* const pOld = pCounts;
        if (pOld && pOld->nWeaks.fetch_add(-1) + -1 == 0)
            ((CountsVirtual*)pOld)->DeleteThis();
    }
};
struct Counted
{
    virtual void Destroy(int nFlags);
    char a08[0x10];                         // 0x08
    int nUses;                              // 0x18
};
struct CountedRef
{
    Counted* p;                             // 0x00

    __forceinline ~CountedRef()
    {
        Counted* const pOld = p;
        if (pOld)
        {
            --pOld->nUses;
            if (pOld->nUses <= 0)
                pOld->Destroy(1);
        }
    }
};
struct Queue
{
    char a00[0xA0];                         // 0x00
    __forceinline ~Queue() { sub_0000000141346740((Queue_1346940*)this); }
};
struct Pool
{
    char a00[0x90];                         // 0x00
    __forceinline ~Pool() { sub_0000000140C0AF10((Pool140C0AF10*)this); }
};
struct HeadLink
{
    Node_14134A530* pNode;                  // 0x00
    long long nTag;                         // 0x08
};
// Jobs handed over from other threads.
struct alignas(16) Handover
{
    long long a00[2];                       // 0x00
    HeadLink tHead;                             // 0x10
    Pool tPool;                             // 0x20

    __forceinline HeadLink Head()
    {
        HeadLink tCurrent = {};
        _InterlockedCompareExchange128((long long volatile*)&tHead, 0, 0, (long long*)&tCurrent);
        return tCurrent;
    }
    __forceinline ~Handover()
    {
        sub_0000000141346BB0((Queue_141346BB0*)this);
        sub_000000014134A530((Owner_14134A530*)this, Head().pNode);
    }
};
struct Section
{
    char a00[0x28];                         // 0x00
    __forceinline ~Section() { DeleteCriticalSection(this); }
};
struct Base_141344340
{
    const void* pVtbl;                      // 0x00

    __forceinline ~Base_141344340() { pVtbl = g_0000000141755610; }
};
struct Worker_141344340 : Base_141344340
{
    void* p08;                              // 0x08
    CountedRef pOwner;                      // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    Weaks tSelf;                            // 0x28
    Queue aQueues30;                        // 0x30
    Queue aQueuesD0;                        // 0xD0
    Queue aQueues170;                       // 0x170
    Handover tHandover;                     // 0x210
    Section tSection;                       // 0x2C0
    void* p2E8;                             // 0x2E8
    Uses tShared;                           // 0x2F0

    ~Worker_141344340();
};

// 0x0000000141344340
Worker_141344340::~Worker_141344340()
{
    pVtbl = g_00000001417F9D50;
}
