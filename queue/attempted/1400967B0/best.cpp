#include <new>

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

struct SharedPtr_140095950
{
    ~SharedPtr_140095950()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    SharedPtr_140095950(SharedPtr_140095950&& tOther)
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    SharedPtr_140095950& operator=(SharedPtr_140095950&& tOther);   // 0x0000000140097000

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

// A shared pointer with an 8-byte value beside it.
struct Value_140095950
{
    SharedPtr_140095950 tShared;      // 0x00
    unsigned long long nValue;        // 0x10
    Value_140095950(Value_140095950&& tOther) : tShared(static_cast<SharedPtr_140095950&&>(tOther.tShared)), nValue(tOther.nValue) {}
    Value_140095950& operator=(Value_140095950&& tOther)
    {
        tShared = static_cast<SharedPtr_140095950&&>(tOther.tShared);
        nValue = tOther.nValue;
        return *this;
    }
};

// An optional value: the pointer and an engaged flag.
struct OptionalShared_140095950
{
    union
    {
        char cEmpty;
        Value_140095950 tValue;       // 0x00
    };
    bool bHasValue;                   // 0x18
    ~OptionalShared_140095950() {}
    void Swap(OptionalShared_140095950& tRight);
};
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950


// std::optional::swap (MSVC STL): swaps two engaged values, or moves the engaged one across and resets it.
// 0x00000001400967B0
void OptionalShared_140095950::Swap(OptionalShared_140095950& tRight)
{
    if (bHasValue)
    {
        if (tRight.bHasValue)
        {
            Value_140095950 tTemp(static_cast<Value_140095950&&>(tValue));
            tValue = static_cast<Value_140095950&&>(tRight.tValue);
            tRight.tValue = static_cast<Value_140095950&&>(tTemp);
        }
        else
        {
            new (&tRight.tValue) Value_140095950(static_cast<Value_140095950&&>(tValue));
            tRight.bHasValue = true;
            sub_0000000140095950(this);
        }
    }
    else if (tRight.bHasValue)
    {
        new (&tValue) Value_140095950(static_cast<Value_140095950&&>(tRight.tValue));
        bHasValue = true;
        sub_0000000140095950(&tRight);
    }
}
