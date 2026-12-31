// iblis: std:c++17
struct IAllocator_140CDAAF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140CDAAF0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_140596970
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void DecWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct WeakPtr_140CDB4E0
{
    void* pObject;                          // 0x00
    RefCount_140596970* pRep;               // 0x08

    __forceinline WeakPtr_140CDB4E0(const WeakPtr_140CDB4E0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    __forceinline ~WeakPtr_140CDB4E0()
    {
        if (pRep)
            pRep->DecWeak();
    }
};
WeakPtr_140CDB4E0* sub_0000000140CDB4E0(const WeakPtr_140CDB4E0* pFirst, const WeakPtr_140CDB4E0* pLast, WeakPtr_140CDB4E0* pDest);   // 0x0000000140CDB4E0
static __forceinline WeakPtr_140CDB4E0* ConstructRange(const WeakPtr_140CDB4E0* pFirst, const WeakPtr_140CDB4E0* pLast, WeakPtr_140CDB4E0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) WeakPtr_140CDB4E0(*pFirst);
    return pDest;
}

struct Vector_140CDAAF0
{
    WeakPtr_140CDB4E0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void DestroyRange(WeakPtr_140CDB4E0* p, WeakPtr_140CDB4E0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~WeakPtr_140CDB4E0();
    }
    __forceinline void FreeData()
    {
        if (!bNotOwned)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
    __forceinline void SetStorage(WeakPtr_140CDB4E0* pNew, unsigned long long nNew)
    {
        const unsigned long long nTagged = nNew & 0x7FFFFFFFFFFFFFFFull;
        pData = pNew;
        reinterpret_cast<unsigned long long*>(this)[2] = nTagged;
    }
    Vector_140CDAAF0& operator=(const Vector_140CDAAF0& tOther);
};

// Copies a list of weak references, reusing the storage when it is large enough.
// 0x0000000140CDAAF0
Vector_140CDAAF0& Vector_140CDAAF0::operator=(const Vector_140CDAAF0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            WeakPtr_140CDB4E0* const pEnd = sub_0000000140CDB4E0(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            WeakPtr_140CDB4E0* const pEnd = sub_0000000140CDB4E0(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            const unsigned long long nNew = tOther.nSize;
            WeakPtr_140CDB4E0* const pNew = static_cast<WeakPtr_140CDB4E0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(WeakPtr_140CDB4E0), 16));
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            SetStorage(pNew, tOther.nSize);
        }
    }
    return *this;
}
