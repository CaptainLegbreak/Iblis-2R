#include <new>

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

    SharedPtr_140085030(SharedPtr_140085030&& tOther)
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    SharedPtr_140085030& operator=(SharedPtr_140085030&& tOther);   // 0x00000001400869B0

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

// A shared pointer with an 8-byte value beside it.
struct Value_140085030
{
    SharedPtr_140085030 tShared;      // 0x00
    unsigned long long nValue;        // 0x10
    Value_140085030(Value_140085030&& tOther) : tShared(static_cast<SharedPtr_140085030&&>(tOther.tShared)), nValue(tOther.nValue) {}
    Value_140085030& operator=(Value_140085030&& tOther)
    {
        tShared = static_cast<SharedPtr_140085030&&>(tOther.tShared);
        nValue = tOther.nValue;
        return *this;
    }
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
    ~OptionalShared_140085030() {}
    void Swap(OptionalShared_140085030& tRight);
};
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030


// std::optional::swap (MSVC STL): swaps two engaged values, or moves the engaged one across and resets it.
// 0x0000000140086160
void OptionalShared_140085030::Swap(OptionalShared_140085030& tRight)
{
    if (bHasValue)
    {
        if (tRight.bHasValue)
        {
            Value_140085030 tTemp(static_cast<Value_140085030&&>(tValue));
            tValue = static_cast<Value_140085030&&>(tRight.tValue);
            tRight.tValue = static_cast<Value_140085030&&>(tTemp);
        }
        else
        {
            new (&tRight.tValue) Value_140085030(static_cast<Value_140085030&&>(tValue));
            tRight.bHasValue = true;
            sub_0000000140085030(this);
        }
    }
    else if (tRight.bHasValue)
    {
        new (&tValue) Value_140085030(static_cast<Value_140085030&&>(tRight.tValue));
        bHasValue = true;
        sub_0000000140085030(&tRight);
    }
}
