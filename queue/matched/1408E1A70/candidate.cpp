
#include <intrin.h>

void sub_000000014089C0D0(void* pItem);   // 0x000000014089C0D0
// iblis: differs this caller passes the item pointer in rcx, which the release path reads
void sub_00000001408AAD30(void* pItem);   // 0x00000001408AAD30
// iblis: differs this caller passes the item pointer in rcx (tail call)

struct RefCount_1408E1A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Object_1408E1A70
{
    void* pItem;                                // 0x00
    void* pObject;                              // 0x08
    RefCount_1408E1A70* pRep;                   // 0x10
    void* pOwned;                               // 0x18

    ~Object_1408E1A70();
};

// 0x00000001408E1A70
Object_1408E1A70::~Object_1408E1A70()
{
    if (pOwned)
        sub_000000014089C0D0(pOwned);
    RefCount_1408E1A70* pCounts = pRep;
    if (pCounts)
    {
        if (_InterlockedExchangeAdd(&pCounts->nUses, -1) == 1)
        {
            pCounts->Destroy();
            long n = _InterlockedExchangeAdd(&pCounts->nWeaks, -1);
            if (n - 1 == 0)
                pCounts->DeleteThis();
        }
    }
    if (pItem)
        sub_00000001408AAD30(pItem);
}
