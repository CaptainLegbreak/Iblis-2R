// iblis: std:c++17
struct IAllocator_14059FC60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14059FC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
struct Vector3_140596970
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Entry_140596970
{
    void* pObject;                          // 0x00
    RefCount_140596970* pRep;               // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    Vector3_140596970 t20;                  // 0x20
    bool b2C;                               // 0x2C

    Entry_140596970(const Entry_140596970& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
        p10 = tOther.p10;
        p18 = tOther.p18;
        t20 = tOther.t20;
        b2C = tOther.b2C;
    }

    __forceinline ~Entry_140596970()
    {
        if (pRep)
            pRep->DecWeak();
    }
};
// The verified body, kept in the unit so that the compiler sees which registers it leaves alone.
// 0x0000000140596970
static __declspec(noinline) Entry_140596970* sub_0000000140596970(const Entry_140596970* pFirst, const Entry_140596970* pLast, Entry_140596970* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_140596970(*pFirst);
    return pDest;
}
struct Item_14059FE30;
Item_14059FE30* sub_000000014059FE30(const Item_14059FE30* pFirst, const Item_14059FE30* pLast, Item_14059FE30* pDest);   // 0x000000014059FE30

struct Vector_14059FC60
{
    Entry_140596970* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void DestroyRange(Entry_140596970* p, Entry_140596970* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Entry_140596970();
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
    __forceinline void SetStorage(Entry_140596970* pNew, unsigned long long nNew)
    {
        const unsigned long long nTagged = nNew & 0x7FFFFFFFFFFFFFFFull;
        pData = pNew;
        reinterpret_cast<unsigned long long*>(this)[2] = nTagged;
    }
    Vector_14059FC60& operator=(const Vector_14059FC60& tOther);
};

// Copies a list of entries that hold weak references, reusing the storage when it is large enough.
// 0x000000014059FC60
Vector_14059FC60& Vector_14059FC60::operator=(const Vector_14059FC60& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_140596970* const pEnd = reinterpret_cast<Entry_140596970*>(sub_000000014059FE30(reinterpret_cast<const Item_14059FE30*>(tOther.pData), reinterpret_cast<const Item_14059FE30*>(tOther.pData + tOther.nSize), reinterpret_cast<Item_14059FE30*>(pData)));
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_140596970* const pEnd = reinterpret_cast<Entry_140596970*>(sub_000000014059FE30(reinterpret_cast<const Item_14059FE30*>(tOther.pData), reinterpret_cast<const Item_14059FE30*>(tOther.pData + nSize), reinterpret_cast<Item_14059FE30*>(pData)));
            sub_0000000140596970(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            const unsigned long long nNew = tOther.nSize;
            Entry_140596970* const pNew = static_cast<Entry_140596970*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140596970), 16));
            sub_0000000140596970(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            SetStorage(pNew, tOther.nSize);
        }
    }
    return *this;
}
