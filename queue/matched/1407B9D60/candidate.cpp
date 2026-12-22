#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_1400DD7A0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1400DD7A0(const Handle_1400DD7A0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1400DD7A0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_1400DD7A0;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_1400DD7A0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_1400DD7A0& tRequest, int nMode);   // 0x00000001407B9E10
    Handle_1400DD7A0 LoadResource(const Request_1400DD7A0& tRequest, int nMode);
};

// Loads a file and returns the resource without the flag.
// 0x00000001407B9D60
Handle_1400DD7A0 Loader_1407B9990::LoadResource(const Request_1400DD7A0& tRequest, int nMode)
{
    const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
    return Handle_1400DD7A0(tLoaded.tResource);
}
