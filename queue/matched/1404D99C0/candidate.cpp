extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

class RefCount_1404D99C0
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};

struct Value_1404D99C0
{
    virtual ~Value_1404D99C0();
    char unk0x08[0x38];
};

struct Optional_1404D99C0
{
    Value_1404D99C0 tValue;
    bool bHasValue;

    void Reset()
    {
        if (bHasValue)
            tValue.~Value_1404D99C0();
        bHasValue = false;
    }
};
struct Object_1404D99C0
{
    void* p00;                              // 0x00
    RefCount_1404D99C0* pRep;               // 0x08
    char unk0x10[0x90];
    Optional_1404D99C0 tOptional;           // 0xA0
};

// Destroys an optional value when there is one, then releases the shared count the object holds.
// 0x00000001404D99C0
Object_1404D99C0* sub_00000001404D99C0(Object_1404D99C0* pThis)
{
    pThis->tOptional.Reset();
    if (pThis->pRep)
        pThis->pRep->DecrementUses();
    return pThis;
}
