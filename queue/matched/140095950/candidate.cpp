extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

// A shared pointer with an 8-byte value beside it.
struct Value_140095950
{
    SharedPtr_140095950 tShared;      // 0x00
    unsigned long long nValue;        // 0x10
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

};

// Empties the optional: destroys the held value (dropping its shared reference) if there is one, then clears the engaged flag.
// 0x0000000140095950
void sub_0000000140095950(OptionalShared_140095950* pOptional)
{
    if (pOptional->bHasValue)
        pOptional->tValue.~Value_140095950();
    pOptional->bHasValue = false;
}
