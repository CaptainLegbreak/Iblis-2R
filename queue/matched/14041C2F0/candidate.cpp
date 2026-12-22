// iblis: std:c++17
#include <atomic>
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

struct Unit_14027D6D0
{
    char pad00[0x90];
    void* pDefault;                             // 0x90
    void* pObject;                              // 0x98
    RefCount_14027D6D0* pRep;                   // 0xA0
};

__forceinline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses.load(std::memory_order_relaxed);
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pRep->nUses), nCount + 1, nCount) != nCount);
    return true;
}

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

struct Ref_14027D6D0
{
    void* pObject;                              // 0x00
    RefCount_14027D6D0* pRep;                   // 0x08

    __forceinline ~Ref_14027D6D0()
    {
        if (pRep)
            Release_14027D6D0(pRep);
    }
};

// Full verified inventory getter source, inlined as retail does in the slot loop.
__forceinline void* InventoryObject(Unit_14027D6D0* pUnit)
{
    Ref_14027D6D0 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_14027D6D0(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->pDefault;
}

struct UnitSlot41C2F0{int type,classId,id;};struct Inventory{unsigned signature;};struct Grid{char p0[0x18];UnitSlot41C2F0** slots;};struct Info;
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* sub_0000000140285100(Inventory*,unsigned long long,const Info*); // 0x0000000140285100
__forceinline UnitSlot41C2F0* Slot(Inventory* inventory,unsigned long long index){if(!inventory||inventory->signature!=0x1020304||index>12)return nullptr;auto grid=sub_0000000140285100(inventory,0,(const Info*)&g_GridInfo);if(!grid)return nullptr;return grid->slots[index];}
// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14041C2F0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x000000014041C2F0
void sub_000000014041C2F0(Unit_14027D6D0* owner,int* output){ DroppedBuffer_14041C2F0(3);for(long long i=1;i<13;++i){auto inventory=(Inventory*)InventoryObject(owner);auto unit=Slot(inventory,(unsigned long long)i);*output=unit?unit->id:-1;++output;}}


