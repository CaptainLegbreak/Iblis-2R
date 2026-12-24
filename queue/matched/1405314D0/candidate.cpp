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
__forceinline void Release_1405314D0(RefCount_00000001407D5F40* pCount)
{
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
}

struct Item_1405314D0
{
    SharedPtr_1400869B0 tShared;             // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15

    Item_1405314D0(Item_1405314D0&& tOther)
        : tShared(static_cast<SharedPtr_1400869B0&&>(tOther.tShared)), n10(tOther.n10), b14(tOther.b14), b15(tOther.b15)
    {
    }
    Item_1405314D0& operator=(Item_1405314D0&& tOther)
    {
        OwnedPair_14050F400(&tShared, &tOther.tShared);
        n10 = tOther.n10;
        b14 = tOther.b14;
        b15 = tOther.b15;
        return *this;
    }
};

struct Owner_1405314D0
{
    char pad00[0x38];
    Item_1405314D0* pBegin;                 // 0x38
    Item_1405314D0* pEnd;                   // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x00000001405314D0
void Owner_1405314D0::RemoveAt(unsigned long long nIndex)
{
    Item_1405314D0 tLast(static_cast<Item_1405314D0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Item_1405314D0&&>(tLast);
    Release_1405314D0(pEnd[-1].tShared.pRefCount);
    --pEnd;
}
