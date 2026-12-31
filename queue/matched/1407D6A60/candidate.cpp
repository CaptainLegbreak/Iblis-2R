// iblis: std:c++17


#include <new>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1407CE1E0
{

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1407CE1E0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407CE1E0(RefCount_1407CE1E0* pRep)
{
    long nCount = *(long*)&pRep->nUses;   // a plain read: an acquiring one would make every path reload the entry
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Weak_1407CE1E0
{
    void* pObject;
    RefCount_1407CE1E0* pRep;
};

struct Shared_1407CE1E0
{
    void* pObject;
    RefCount_1407CE1E0* pRep;
    Shared_1407CE1E0(const Shared_1407CE1E0& o) : pObject(o.pObject), pRep(o.pRep) {}
    Shared_1407CE1E0(const Weak_1407CE1E0& tWeak)
    {
        pObject = tWeak.pObject;
        RefCount_1407CE1E0* p = tWeak.pRep;
        pRep = p;
        if (p && !IncrementIfNonZero_1407CE1E0(p))
            pObject = 0;
    }
};

struct Entry_1407CE1E0
{
    unsigned int nId;                       // 0x00
    int unk0x04;
    char tData[8];                          // 0x08
};

struct EntryRef_1407CE1E0
{
    Entry_1407CE1E0* pEntry;
    EntryRef_1407CE1E0(const EntryRef_1407CE1E0& o) : pEntry(o.pEntry) {}
};

struct Owner_1407CE1E0
{
    unsigned int nId;
};

// non-original: the linker knew that these two keep no reference to the slot
__declspec(noalias) EntryRef_1407CE1E0 sub_00000001407CF2F0(unsigned int nId);   // 0x00000001407CF2F0
// iblis: differs the callee returns its one-pointer entry reference; the copied body uses its own name for it
__declspec(noalias) void sub_00000001407CEBA0(unsigned int nId, Shared_1407CE1E0 tShared, void* pData);   // 0x00000001407CEBA0
void sub_00000001407CFAC0(int nId);   // 0x00000001407CFAC0

// 0x00000001407CE1E0
static __declspec(noinline) void sub_00000001407CE1E0(Owner_1407CE1E0* pThis, const Weak_1407CE1E0* pWeak)
{
    EntryRef_1407CE1E0 tRef = sub_00000001407CF2F0(pThis->nId);
    void* pData = tRef.pEntry->tData;
    if (tRef.pEntry)
    {
        sub_00000001407CEBA0(pThis->nId, *pWeak, pData);
        sub_00000001407CFAC0(tRef.pEntry->nId);
    }
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_00000001407CE1E0((Owner_1407CE1E0*)a0, (const Weak_1407CE1E0*)a1);
}
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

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
        long nCount = *(long*)&nUses;       // a plain read: an acquiring one makes every path read the handle's count again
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

static __forceinline void Ask_sub_00000001407CE1E0(Request_1407D6A60* a0, Handle_1405DB680* a1) { ::Known_1407CE1E0::Call(a0, a1); }

// Passes the holder's id and a locked reference to its resource (null when it has expired) on to 0x1407CE1E0.
// 0x00000001407D6A60
bool sub_00000001407D6A60(Holder_1407D6A60* pHolder)
{
    Request_1407D6A60 tRequest = { pHolder->nId, pHolder->tResource };
    Ask_sub_00000001407CE1E0(&tRequest, &tRequest.tResource);
    return true;
}
