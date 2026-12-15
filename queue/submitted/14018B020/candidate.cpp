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

struct SharedPtr_14018B020
{
    ~SharedPtr_14018B020()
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

// An optional shared pointer: the pointer and an engaged flag.
struct OptionalShared_14018B020
{
    union
    {
        char cEmpty;
        SharedPtr_14018B020 tValue;   // 0x00
    };
    bool bHasValue;                   // 0x10

};

// Empties the optional: drops the held shared reference if there is one, then clears the engaged flag.
// 0x000000014018B020
void sub_000000014018B020(OptionalShared_14018B020* pOptional)
{
    if (pOptional->bHasValue)
        pOptional->tValue.~SharedPtr_14018B020();
    pOptional->bHasValue = false;
}
