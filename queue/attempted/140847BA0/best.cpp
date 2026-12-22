// iblis: std:c++17
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct Resource_14064AE30;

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
struct Handle_14064AE30
{
    Resource_14064AE30* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14064AE30(const Handle_14064AE30& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Handle_14064AE30(Handle_14064AE30&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~Handle_14064AE30()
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

// The resource's id and a live reference to it.
struct Request_140847BA0
{
    int nId;                                // 0x00
    Handle_14064AE30 tResource;             // 0x08
};

struct Holder_140847BA0
{
    char unk0x00[0x08];
    int nId;                                // 0x08
    char unk0x0C[0x10 - 0x0C];
    Handle_14064AE30 tResource;             // 0x10 (a weak reference)
};

void sub_000000014083F340(Request_140847BA0* pRequest, Handle_14064AE30* pResource);   // 0x000000014083F340

// Passes the holder's id and a locked reference to its resource (null when it has expired) on to 0x14083F340.
// 0x0000000140847BA0
bool sub_0000000140847BA0(Holder_140847BA0* pHolder)
{
    Request_140847BA0 tRequest = { pHolder->nId, pHolder->tResource };
    sub_000000014083F340(&tRequest, &tRequest.tResource);
    return true;
}
