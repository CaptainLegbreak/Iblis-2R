// iblis: std:c++17
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A shared object's reference counts.
struct RefCount_14064E7C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

// A reference that keeps its object only if it is still alive when copied.
struct Entry_14064E7C0
{
    void* pObject;                          // 0x00
    RefCount_14064E7C0* pRep;               // 0x08

    __forceinline Entry_14064E7C0(const Entry_14064E7C0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Entry_14064E7C0(Entry_14064E7C0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Entry_14064E7C0()
    {
        if (RefCount_14064E7C0* p = pRep)
            p->Decref();
    }
};

struct Vector_14064E7C0
{
    Entry_14064E7C0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;      // 0x10
            unsigned long long bNotOwned : 1;
        };
        long long nWord;                    // the same word: negative when the data is not owned
    };

    __forceinline Entry_14064E7C0& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nGrown = nCapacity + (nCapacity >> 1);
            const unsigned long long& nMax = nGrown >= nRequired ? nGrown : nRequired;
            unsigned long long nNew = nMax;
            nCapacity = nNew;
            Entry_14064E7C0* pNew = (Entry_14064E7C0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14064E7C0), 0x10);
            Entry_14064E7C0* pOut = pNew;
            Entry_14064E7C0* pEnd = pData + nSize;
            for (Entry_14064E7C0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14064E7C0(static_cast<Entry_14064E7C0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14064E7C0* p = pData; p != pEnd; ++p)
                p->~Entry_14064E7C0();
            if (nWord >= 0)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_14064E7C0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_14064E7C0* pTo = pData + nSize;
        if (nIndex < nSize)
            new (pTo) Entry_14064E7C0(static_cast<const Entry_14064E7C0&>(pData[nIndex]));
        else
            new (pTo) Entry_14064E7C0(tValue);
        ++nSize;
    }
};
extern Vector_14064E7C0 g_0000000141E28FA0;   // 0x0000000141E28FA0
// iblis: differs the same object seen through this vector element

// Appends an element, which may be one of the vector's own, to the one vector every caller uses.
// 0x000000014064E7C0
void PushBack_14064E7C0(Vector_14064E7C0* pVector, const Entry_14064E7C0& tValue)
{
    g_0000000141E28FA0.PushBack(tValue);
}
