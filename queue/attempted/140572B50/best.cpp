#include <intrin.h>
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

class RefCount_0000000140847080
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
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct SharedPtr_140572B50
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_140572B50(const SharedPtr_140572B50& tOther, int)   // locks: empty when it has expired
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_140572B50(const SharedPtr_140572B50&);
    ~SharedPtr_140572B50()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Owner_140572B50;
void sub_000000014054D280(Owner_140572B50* pOwner, SharedPtr_140572B50 tValue, void* pContext, int nIndex, unsigned short nFlags);   // 0x000000014054D280

struct Owner_140572B50
{
    char pad00[0x10];
    void* pContext;                         // 0x10

    void Add(SharedPtr_140572B50 tValue, SharedPtr_140572B50 tUnused);
};

// Passes on a locked copy of tValue (empty when it has expired) when it holds an object.
// 0x0000000140572B50
void Owner_140572B50::Add(SharedPtr_140572B50 tValue, SharedPtr_140572B50 tUnused)
{
    if (tValue.pObject)
    {
        sub_000000014054D280(this, SharedPtr_140572B50(tValue, 0), this->pContext, -1, 0);
    }
}
