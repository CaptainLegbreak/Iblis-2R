// iblis: std:c++17
// finds the object for a key, making and listing it the first time, and asks it
#include <new>
struct IMemory_1412AE350
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1412AE350
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1412AE350* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1412AE350* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_1412AE350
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
struct Shared_1412AE350
{
    void* pObject;                          // 0x00
    Count_1412AE350* pCount;                        // 0x08

    __forceinline Shared_1412AE350() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1412AE350(Shared_1412AE350&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline Shared_1412AE350& operator=(Shared_1412AE350&& t)
    {
        Shared_1412AE350 tNew(static_cast<Shared_1412AE350&&>(t));
        *static_cast<void* volatile*>(&pObject) = tNew.pObject;
        Count_1412AE350* const b = *static_cast<Count_1412AE350* volatile*>(&pCount);
        pCount = tNew.pCount;
        tNew.pCount = b;
        return *this;
    }
    __forceinline ~Shared_1412AE350()
    {
        Count_1412AE350* const p = pCount;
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
typedef void* Entry_1412AE350;

struct Vector_1412AE350
{
    Entry_1412AE350* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1412AE350& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1412AE350* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1412AE350*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1412AE350**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1412AE350* p, Entry_1412AE350* pEnd, Entry_1412AE350* pTo)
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
            Entry_1412AE350* const pNew = static_cast<Entry_1412AE350*>(Allocate(nNew * sizeof(Entry_1412AE350), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1412AE350& tValue);
};

__forceinline void Vector_1412AE350::PushBack(const Entry_1412AE350& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1412AE350* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

Shared_1412AE350 sub_00000001412AE720();   // 0x00000001412AE720
struct Owner_1412AE350
{
    Vector_1412AE350 tInOrder;                            // 0x00
    void* aByKey;                           // 0x18

    void* Get(void* pKey, void* pArgument);
};
__declspec(noalias) Shared_1412AE350* sub_0000000140CDAD00(void* pTable, void** ppKey);   // 0x0000000140CDAD00
// iblis: differs the same function, seen through the types this unit names
__declspec(noalias) void* sub_00000001412AC500(void* pObject, void* pArgument);   // 0x00000001412AC500

// 0x00000001412AE350
void* Owner_1412AE350::Get(void* pKey, void* pArgument)
{
    Shared_1412AE350* const pSlot = sub_0000000140CDAD00(&aByKey, &pKey);
    if (!pSlot->pObject)
    {
        *pSlot = sub_00000001412AE720();
        void* const pObject = pSlot->pObject;
        tInOrder.PushBack(pObject);
    }
    return sub_00000001412AC500(pSlot->pObject, pArgument);
}
