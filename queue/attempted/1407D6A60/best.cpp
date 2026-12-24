// iblis: std:c++17
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct Resource_1405DB680;

class RefCount_00000001407D5F40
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
struct Handle_1405DB680
{
    Resource_1405DB680* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1405DB680(const Handle_1405DB680& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Handle_1405DB680(Handle_1405DB680&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~Handle_1405DB680()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

// The resource's id and a live reference to it.
struct Request_1407D6A60
{
    int nId;                                // 0x00
    Handle_1405DB680 tResource;             // 0x08
};

struct Holder_1407D6A60
{
    char unk0x00[0x08];
    int nId;                                // 0x08
    char unk0x0C[0x10 - 0x0C];
    Handle_1405DB680 tResource;             // 0x10 (a weak reference)
};

void sub_00000001407CE1E0(Request_1407D6A60* pRequest, Handle_1405DB680* pResource);   // 0x00000001407CE1E0

// Passes the holder's id and a locked reference to its resource (null when it has expired) on to 0x1407CE1E0.
// 0x00000001407D6A60
bool sub_00000001407D6A60(Holder_1407D6A60* pHolder)
{
    Request_1407D6A60 tRequest = { pHolder->nId, pHolder->tResource };
    sub_00000001407CE1E0(&tRequest, &tRequest.tResource);
    return true;
}
