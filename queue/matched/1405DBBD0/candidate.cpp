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
struct Element_140548580;
void sub_0000000140548580(Element_140548580* pFirst, Element_140548580* pLast);   // 0x0000000140548580

struct Vector_1405DBBD0
{
    Entry_1405DB680* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern Vector_1405DBBD0 g_0000000141996CF0;   // 0x0000000141996CF0

// Appends an element to the global array, which may be one of its own; link-time code generation put the array in for the
// method's own pointer.
// 0x00000001405DBBD0
void sub_00000001405DBBD0(void* pUnused, Entry_1405DB680& tValue)
{
    Vector_1405DBBD0& tVector = g_0000000141996CF0;
    unsigned long long nIndex = &tValue - tVector.pData;
    if (g_0000000141996CF0.nSize == tVector.nCapacity)
    {
        unsigned long long nRequired = tVector.nCapacity + 1;
        if (nRequired > tVector.nCapacity)
        {
            unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            tVector.nCapacity = nNew;
            Entry_1405DB680* pNew = (Entry_1405DB680*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1405DB680), 0x10);
            Entry_1405DB680* pOut = pNew;
            Entry_1405DB680* pEnd = tVector.pData + g_0000000141996CF0.nSize;
            for (Entry_1405DB680* p = tVector.pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1405DB680(static_cast<Entry_1405DB680&&>(*p));
            sub_0000000140548580(reinterpret_cast<Element_140548580*>(tVector.pData), reinterpret_cast<Element_140548580*>(tVector.pData + g_0000000141996CF0.nSize));
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_1405DB680* pTo = tVector.pData + g_0000000141996CF0.nSize;
    if (nIndex < g_0000000141996CF0.nSize)
        new (pTo) Entry_1405DB680(static_cast<Entry_1405DB680&&>(tVector.pData[nIndex]));
    else
        new (pTo) Entry_1405DB680(static_cast<Entry_1405DB680&&>(tValue));
    ++g_0000000141996CF0.nSize;
}
