// Destructor body: destroys the optional member when it holds a value, then releases the shared reference.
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

struct Value_0000000140548210
{
    virtual void Destroy(bool bFree);
    char _unk0x08[0x38];
};

struct Object_0000000140548210
{
    void* pObject;                              // 0x000
    RefCount_0000000140847080* pRefCount;       // 0x008
    char _unk0x010[0x90];
    Value_0000000140548210 tValue;              // 0x0A0
    bool bHasValue;                             // 0x0E0
};

// 0x0000000140548210
Object_0000000140548210* sub_0000000140548210(Object_0000000140548210* pThis)
{
    if (pThis->bHasValue)
    {
        pThis->tValue.Destroy(false);
        pThis->bHasValue = false;
    }
    RefCount_0000000140847080* pCount = pThis->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
    return pThis;
}
