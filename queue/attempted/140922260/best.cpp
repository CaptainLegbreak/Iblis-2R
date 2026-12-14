// 0x0000000140922260  locks a weak reference and reads the referenced object's value (0 if it is gone)

extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140922260_RefCount
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;      // 0x10
    virtual void DeleteThis() = 0;   // 0x18
    long volatile nUses;             // 0x08
    long volatile nWeaks;            // 0x0C

    bool IncrefNz()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
            {
                return false;
            }
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    void Decwref()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) - 1 == 0)
        {
            DeleteThis();
        }
    }
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct sub_0000000140922260_Object
{
    char _unk0x00[0x8];
    int nValue;   // 0x08
};

struct sub_0000000140922260_Weak
{
    sub_0000000140922260_Object* pObject;     // 0x00
    sub_0000000140922260_RefCount* pRep;      // 0x08
};

// 0x0000000140922260
int sub_0000000140922260(sub_0000000140922260_Weak* pWeak)
{
    int nValue = 0;
    sub_0000000140922260_RefCount* pRep = pWeak->pRep;
    if (pRep && pRep->IncrefNz())
    {
        sub_0000000140922260_Object* pObject = pWeak->pObject;
        if (pObject)
        {
            nValue = pObject->nValue;
        }
        pRep->Decref();
    }
    return nValue;
}
