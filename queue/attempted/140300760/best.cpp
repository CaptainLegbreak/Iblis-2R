#include <atomic>
#include <cstring>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// Reconstructed game control block: two reserved slots precede destroy/delete.
// Atomic counters retain the observed increment-if-live and acq_rel release behavior.
struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

__forceinline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0*rep){long count=rep->nUses.load(std::memory_order_relaxed);while(count){long previous=_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&rep->nUses),count+1,count);if(previous==count)return true;count=previous;}return false;}
__forceinline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct State{virtual void Slot0();virtual void Slot1();virtual int Get();};struct Pair{State*ptr;RefCount_14027D6D0*rep;};extern Pair g_normal; // 0x0000000141E15418
extern Pair g_special; // 0x0000000141E15428
struct Unit{int type;char pad4[0x124];unsigned flags;};// Specific two-pointer acquisition prefix: failed increment clears the callable pointer while retaining the observed common control release.
struct Hold{State*ptr;RefCount_14027D6D0*rep;__forceinline Hold(Pair&pair):ptr(pair.ptr),rep(pair.rep){if(rep&&!IncrementIfNonZero_14027D6D0(rep))ptr=nullptr;}__forceinline ~Hold(){if(rep)Release_14027D6D0(rep);}};
__forceinline bool Compare(Pair&pair,int desired){Hold hold(pair);int value=-1;if(hold.ptr)value=hold.ptr->Get();return value==desired;}
// 0x0000000140300760
bool sub_0000000140300760(Unit*unit,Unit*owner,int desired){if(!unit||static_cast<unsigned>(desired)>2)return false;if(unit->type==3||unit->type==4){unit=owner;if(!unit)return false;}if(unit->flags&0x4000000)return Compare(g_special,desired);return Compare(g_normal,desired);}
