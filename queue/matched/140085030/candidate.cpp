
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

struct SharedPtr_140085030
{
    ~SharedPtr_140085030()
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

// A shared pointer with an 8-byte value beside it.
struct Value_140085030
{
    SharedPtr_140085030 tShared;      // 0x00
    unsigned long long nValue;        // 0x10
};

// An optional value: the pointer and an engaged flag.
struct OptionalShared_140085030
{
    union
    {
        char cEmpty;
        Value_140085030 tValue;       // 0x00
    };
    bool bHasValue;                   // 0x18

};

// Empties the optional: destroys the held value (dropping its shared reference) if there is one, then clears the engaged flag.
// 0x0000000140085030
void sub_0000000140085030(OptionalShared_140085030* pOptional)
{
    if (pOptional->bHasValue)
        pOptional->tValue.~Value_140085030();
    pOptional->bHasValue = false;
}
