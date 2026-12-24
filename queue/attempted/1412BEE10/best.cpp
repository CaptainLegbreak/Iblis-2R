extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

class RefCount_1412BEE10
{
public:
    virtual void Unknown0() = 0;
    virtual void Unknown1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }

    void Incwref()
    {
        _InterlockedExchangeAdd(&nWeaks, 1);
    }

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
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

class Target_1412BEE10
{
public:
    virtual void Unknown0() = 0;
    virtual void Unknown1() = 0;
    virtual void Unknown2() = 0;
    virtual void Unknown3() = 0;
    virtual void Unknown4() = 0;
    virtual void Unknown5() = 0;
    virtual int Notify(void* pArg, unsigned long long nCount) = 0;
};

struct StrongRef_1412BEE10
{
    Target_1412BEE10* pObject = nullptr;
    RefCount_1412BEE10* pRep = nullptr;

    void Reset()
    {
        if (pRep)
            pRep->Decref();
        pObject = nullptr;
        pRep = nullptr;
    }

    ~StrongRef_1412BEE10()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct WeakRef_1412BEE10
{
    Target_1412BEE10* pObject = nullptr;
    RefCount_1412BEE10* pRep = nullptr;

    WeakRef_1412BEE10() = default;

    explicit WeakRef_1412BEE10(const StrongRef_1412BEE10& tStrong)
        : pObject(tStrong.pObject), pRep(tStrong.pRep)
    {
        pRep->Incwref();
    }

    ~WeakRef_1412BEE10()
    {
        if (pRep)
            pRep->Decwref();
    }

    void Lock(StrongRef_1412BEE10& tOut) const
    {
        tOut.pRep = pRep;
        if (pRep && pRep->IncrefNz())
            tOut.pObject = pObject;
        else
            tOut.pRep = nullptr;
    }
};

struct Owner_1412BEE10
{
    char pad00[0x20];
    WeakRef_1412BEE10 tTarget;              // 0x20
};

// 0x00000001412BEE10
bool sub_00000001412BEE10(Owner_1412BEE10* pOwner, void* pArg, unsigned int nCount)
{
    StrongRef_1412BEE10 tTarget;
    pOwner->tTarget.Lock(tTarget);
    if (!tTarget.pObject || !nCount)
        return false;

    if (tTarget.pObject->Notify(pArg, nCount) == 1)
    {
        WeakRef_1412BEE10 tWeak(tTarget);
        tTarget.Reset();
        tWeak.Lock(tTarget);
        if (tTarget.pRep)
            return false;
    }
    return true;
}
