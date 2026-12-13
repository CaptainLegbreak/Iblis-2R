extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

class RefCount_140189260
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
        if (_InterlockedDecrement(&nWeaks) == 0)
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

struct SharedPtr_140189260
{
    void* pObject;                          // 0x00
    RefCount_140189260* pRep;               // 0x08
};

// 0x0000000140189260
void sub_0000000140189260(void* pOwner, SharedPtr_140189260* pPointer)
{
    if (pPointer->pRep)
        pPointer->pRep->DecrementUses();
}
