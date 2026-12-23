#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count (moved by 0x140097000).
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_140097000(SharedPtr_140097000&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    __forceinline ~SharedPtr_140097000()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_0000000140847080* pCount = pRefCount;
                pCount->Destroy();
                long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nCount - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
SharedPtr_140097000* OwnedPair_14057DE10(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

// Drops one reference through a count already read (the element's destroy path).
__forceinline void Release_14057A630(RefCount_0000000140847080* pCount)
{
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
}

struct Owner_14057A630
{
    char pad00[0x38];
    SharedPtr_140097000* pBegin;             // 0x38
    SharedPtr_140097000* pEnd;               // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x000000014057A630
void Owner_14057A630::RemoveAt(unsigned long long nIndex)
{
    SharedPtr_140097000 tLast(static_cast<SharedPtr_140097000&&>(pEnd[-1]));
    OwnedPair_14057DE10(&pBegin[nIndex], &tLast);
    Release_14057A630(pEnd[-1].pRefCount);
    --pEnd;
}
