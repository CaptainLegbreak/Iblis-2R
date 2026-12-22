extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

class RefCount_140548210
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

struct Value_140548210
{
    virtual ~Value_140548210();
    char unk0x08[0x38];
};

struct Optional_140548210
{
    Value_140548210 tValue;
    bool bHasValue;

    void Reset()
    {
        if (bHasValue)
            tValue.~Value_140548210();
        bHasValue = false;
    }
};
struct Object_140548210
{
    void* p00;                              // 0x00
    RefCount_140548210* pRep;               // 0x08
    char unk0x10[0x90];
    Optional_140548210 tOptional;           // 0xA0
};

// Destroys an optional value when there is one, then releases the shared count the object holds.
// 0x0000000140548210
Object_140548210* sub_0000000140548210(Object_140548210* pThis)
{
    pThis->tOptional.Reset();
    if (pThis->pRep)
        pThis->pRep->DecrementUses();
    return pThis;
}
