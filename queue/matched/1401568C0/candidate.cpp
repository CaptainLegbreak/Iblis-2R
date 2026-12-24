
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

struct SharedPtr_1401568C0
{
    ~SharedPtr_1401568C0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

// An optional shared pointer: the pointer and an engaged flag.
struct OptionalShared_1401568C0
{
    union
    {
        char cEmpty;
        SharedPtr_1401568C0 tValue;   // 0x00
    };
    bool bHasValue;                   // 0x10

};

// Empties the optional: drops the held shared reference if there is one, then clears the engaged flag.
// 0x00000001401568C0
void sub_00000001401568C0(OptionalShared_1401568C0* pOptional)
{
    if (pOptional->bHasValue)
        pOptional->tValue.~SharedPtr_1401568C0();
    pOptional->bHasValue = false;
}
