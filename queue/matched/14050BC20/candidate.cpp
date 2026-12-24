#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count (moved by 0x1400869B0).
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_1400869B0(SharedPtr_1400869B0&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    __forceinline ~SharedPtr_1400869B0()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_00000001407D5F40* pCount = pRefCount;
                pCount->Destroy();
                long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nCount - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
SharedPtr_1400869B0* OwnedPair_14050F400(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

// Drops one reference through a count already read (the element's destroy path).
__forceinline void Release_14050BC20(RefCount_00000001407D5F40* pCount)
{
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
}

struct Owner_14050BC20
{
    char pad00[0x38];
    SharedPtr_1400869B0* pBegin;             // 0x38
    SharedPtr_1400869B0* pEnd;               // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x000000014050BC20
void Owner_14050BC20::RemoveAt(unsigned long long nIndex)
{
    SharedPtr_1400869B0 tLast(static_cast<SharedPtr_1400869B0&&>(pEnd[-1]));
    OwnedPair_14050F400(&pBegin[nIndex], &tLast);
    Release_14050BC20(pEnd[-1].pRefCount);
    --pEnd;
}
