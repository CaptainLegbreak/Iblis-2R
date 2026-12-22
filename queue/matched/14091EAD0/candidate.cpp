extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140548190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;      // 0x08
    std::atomic<long> nWeaks; // 0x0C
};

struct SharedPtr_140548190
{
    void* pObject;            // 0x00
    RefCount_140548190* pRep; // 0x08

    ~SharedPtr_140548190()
    {
        RefCount_140548190* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (pCount->nWeaks.fetch_add(-1) - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};
// iblis: differs the weak count is an atomic here: its release compiles as old - 1 == 0, as in the image

void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast); // 0x0000000140548190
struct Resource_14091E930
{
    void Release();   // 0x000000014091E930
};

struct Source_14091EAD0
{
    char pad00[0xC4];
    volatile long nRefs; // 0xC4
};

struct View_14091EAD0
{
    char pad00[8];
    Source_14091EAD0* pSource; // 0x08
    char pad10[0x10];
    SharedPtr_140548190 tCurrent; // 0x20
    char pad30[8];
    SharedPtr_140548190* pItems; // 0x38
    unsigned long long nItems;   // 0x40

    void SetSource(Source_14091EAD0* const& pNew);
};

// Points the view at another source: drops the items and the current entry, then swaps the counted source pointer.
// 0x000000014091EAD0
void View_14091EAD0::SetSource(Source_14091EAD0* const& pNew)
{
    if (pSource == pNew)
        return;
    sub_0000000140548190(pItems, pItems + nItems);
    nItems = 0;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    {
        SharedPtr_140548190 tOld;
        tOld.pObject = tCurrent.pObject;
        tOld.pRep = tCurrent.pRep;
        tCurrent.pObject = nullptr;
        tCurrent.pRep = nullptr;
    }
    Source_14091EAD0* pSet = pNew;
    if (pSet != pSource)
    {
        if (pSource)
            reinterpret_cast<Resource_14091E930*>(pSource)->Release();
        pSource = pSet;
        if (pSet)
            _InterlockedExchangeAdd(&pSet->nRefs, 1);
    }
}
