// iblis: std:c++17
// finds the object for a key, making and listing it the first time, and asks it
#include <new>
struct IMemory_141334DD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_141334DD0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_141334DD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_141334DD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_141334DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_141334DD0
{
    void* pObject;                          // 0x00
    Count_141334DD0* pCount;                        // 0x08

    __forceinline Shared_141334DD0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_141334DD0(Shared_141334DD0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline Shared_141334DD0& operator=(Shared_141334DD0&& t)
    {
        Shared_141334DD0 tNew(static_cast<Shared_141334DD0&&>(t));
        *static_cast<void* volatile*>(&pObject) = tNew.pObject;
        Count_141334DD0* const b = *static_cast<Count_141334DD0* volatile*>(&pCount);
        pCount = tNew.pCount;
        tNew.pCount = b;
        return *this;
    }
    __forceinline ~Shared_141334DD0()
    {
        Count_141334DD0* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            long nLeft = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1);
            nLeft -= 1;
            if (!nLeft)
                p->DeleteThis();
        }
    }
};
typedef void* Entry_141334DD0;

struct Vector_141334DD0
{
    Entry_141334DD0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_141334DD0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_141334DD0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_141334DD0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_141334DD0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_141334DD0* p, Entry_141334DD0* pEnd, Entry_141334DD0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_141334DD0* const pNew = static_cast<Entry_141334DD0*>(Allocate(nNew * sizeof(Entry_141334DD0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_141334DD0& tValue);
};

__forceinline void Vector_141334DD0::PushBack(const Entry_141334DD0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_141334DD0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

Shared_141334DD0 sub_00000001413351A0();   // 0x00000001413351A0
struct Owner_141334DD0
{
    Vector_141334DD0 tInOrder;                            // 0x00
    void* aByKey;                           // 0x18

    void* Get(void* pKey, void* pArgument);
};
__declspec(noalias) Shared_141334DD0* sub_0000000140D5EF60(void* pTable, void** ppKey);   // 0x0000000140D5EF60
// iblis: differs the same function, seen through the types this unit names
__declspec(noalias) void* sub_0000000141332FD0(void* pObject, void* pArgument);   // 0x0000000141332FD0

// 0x0000000141334DD0
void* Owner_141334DD0::Get(void* pKey, void* pArgument)
{
    Shared_141334DD0* const pSlot = sub_0000000140D5EF60(&aByKey, &pKey);
    if (!pSlot->pObject)
    {
        *pSlot = sub_00000001413351A0();
        void* const pObject = pSlot->pObject;
        tInOrder.PushBack(pObject);
    }
    return sub_0000000141332FD0(pSlot->pObject, pArgument);
}
