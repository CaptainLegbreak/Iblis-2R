#include <intrin.h>

class RefCount_14054B6E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Object_14054B6E0;

struct SharedPtr_14054B6E0
{
    Object_14054B6E0* p;
    RefCount_14054B6E0* pRefCount;

    ~SharedPtr_14054B6E0()
    {
        RefCount_14054B6E0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Handle_14054B6E0
{
    Object_14054B6E0* p;
    RefCount_14054B6E0* pRefCount;

    // Takes a reference only while the object is still alive.
    explicit Handle_14054B6E0(const SharedPtr_14054B6E0& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            p = nullptr;
    }
};

struct Request_14054B6E0
{
    Handle_14054B6E0 tTarget;           // 0x00
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    int n24;                            // 0x24

    Request_14054B6E0(SharedPtr_14054B6E0 pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond);
};

// 0x000000014054B6E0
Request_14054B6E0::Request_14054B6E0(SharedPtr_14054B6E0 pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond)
    : tTarget(pTarget), p10(pFirst), p18(pSecond), n20(nFirst), n24(nSecond)
{
}
