// iblis: std:c++17
// the list that keeps loaded resources alive
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct Entry_1405DB680
{
    Handle_1405DB680 tResource;             // 0x00
    int nValue;                             // 0x10
    __forceinline Entry_1405DB680(const Handle_1405DB680& t) : tResource(t), nValue(0) {}
    __forceinline Entry_1405DB680(Entry_1405DB680&& t) : tResource(static_cast<Handle_1405DB680&&>(t.tResource)), nValue(t.nValue) {}
};
struct Vector_1405DBBD0
{
    Entry_1405DB680* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern Vector_1405DBBD0 g_0000000141996CF0;   // 0x0000000141996CF0

// Two pointers owned together; moving takes both and clears them in the source.
struct OwnedPair_14050F400
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F400(OwnedPair_14050F400&& tOther);   // 0x00000001400869B0
};

// Drops the resource from the global keep-alive list: the last entry takes its place and the list shrinks by one.
// Always true.
// 0x00000001405DB8E0
bool sub_00000001405DB8E0(const Handle_1405DB680* pResource)
{
    Vector_1405DBBD0& tVector = g_0000000141996CF0;
    Entry_1405DB680* p = tVector.pData;
    Entry_1405DB680* pEnd = tVector.pData + tVector.nSize;
    Resource_1405DB680* pObject = pResource->pObject;
    for (; p != pEnd; ++p)
    {
        if (p->tResource.pObject == pObject)
        {
            Entry_1405DB680* pLast = pEnd - 1;
            if (p != pLast)
            {
                new (&p->tResource) OwnedPair_14050F400(static_cast<OwnedPair_14050F400&&>(*reinterpret_cast<OwnedPair_14050F400*>(&pLast->tResource)));
                p->nValue = pLast->nValue;
            }
            --tVector.nSize;
            if (RefCount_00000001407D5F40* pCount = pLast->tResource.pRefCount)
            {
                if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
                {
                    pCount->Destroy();
                    const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                    if (nLeft - 1 == 0)
                        pCount->DeleteThis();
                }
            }
            return true;
        }
    }
    return true;
}
