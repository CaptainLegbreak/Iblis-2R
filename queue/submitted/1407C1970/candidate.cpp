// iblis: std:c++17
// appends an element by moving it in; it may be one of the array's own
#include <new>
struct IMemory_1407C1970
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1407C1970* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

extern "C" [[noreturn]] void abort();   // 0x000000014157AA18
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)
struct Slot_1407C1970
{
    void* pThread;                          // 0x00

    __forceinline Slot_1407C1970(Slot_1407C1970&& t) : pThread(t.Release()) {}
    __forceinline void* Release() { void* const p = pThread; pThread = nullptr; return p; }
};
struct Gate_1407C1970
{
    volatile long long nBusy;               // 0x00

    __forceinline Gate_1407C1970() : nBusy(0) {}
    __forceinline ~Gate_1407C1970()
    {
        while (nBusy)
            _mm_pause();
    }
};
struct Item_1407C1970
{
    Slot_1407C1970 tSlot;                           // 0x00
    Gate_1407C1970 tGate;                           // 0x08
    void* p10;                              // 0x10

    __forceinline Item_1407C1970(Item_1407C1970&& t) : tSlot(static_cast<Slot_1407C1970&&>(t.tSlot)), p10(nullptr) {}
    __forceinline ~Item_1407C1970() { if (tSlot.pThread) abort(); }
};

struct Vector_1407C1970
{
    Item_1407C1970* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1407C1970& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1407C1970* p, Item_1407C1970* pEnd, Item_1407C1970* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1407C1970(static_cast<Item_1407C1970&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1407C1970* p, Item_1407C1970* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1407C1970();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1407C1970* const pNew = static_cast<Item_1407C1970*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1407C1970), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Item_1407C1970&& tValue);
};

// 0x00000001407C1970
void Vector_1407C1970::PushBack(Item_1407C1970&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1407C1970* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1407C1970(static_cast<Item_1407C1970&&>(pData[nIndex]));
    else
        new (pTo) Item_1407C1970(static_cast<Item_1407C1970&&>(tValue));
    ++nSize;
}
