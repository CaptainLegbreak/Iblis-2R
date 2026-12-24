// iblis: std:c++17
// appends an element by moving it in; it may be one of the array's own
#include <new>
struct IMemory_140751120
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140751120* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

extern "C" [[noreturn]] void abort();   // 0x00000001414E816C
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)
struct Slot_140751120
{
    void* pThread;                          // 0x00

    __forceinline Slot_140751120(Slot_140751120&& t) : pThread(t.Release()) {}
    __forceinline void* Release() { void* const p = pThread; pThread = nullptr; return p; }
};
struct Gate_140751120
{
    volatile long long nBusy;               // 0x00

    __forceinline Gate_140751120() : nBusy(0) {}
    __forceinline ~Gate_140751120()
    {
        while (nBusy)
            _mm_pause();
    }
};
struct Item_140751120
{
    Slot_140751120 tSlot;                           // 0x00
    Gate_140751120 tGate;                           // 0x08
    void* p10;                              // 0x10

    __forceinline Item_140751120(Item_140751120&& t) : tSlot(static_cast<Slot_140751120&&>(t.tSlot)), p10(nullptr) {}
    __forceinline ~Item_140751120() { if (tSlot.pThread) abort(); }
};

struct Vector_140751120
{
    Item_140751120* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140751120& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_140751120* p, Item_140751120* pEnd, Item_140751120* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140751120(static_cast<Item_140751120&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140751120* p, Item_140751120* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140751120();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140751120* const pNew = static_cast<Item_140751120*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140751120), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Item_140751120&& tValue);
};

// 0x0000000140751120
void Vector_140751120::PushBack(Item_140751120&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140751120* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140751120(static_cast<Item_140751120&&>(pData[nIndex]));
    else
        new (pTo) Item_140751120(static_cast<Item_140751120&&>(tValue));
    ++nSize;
}
