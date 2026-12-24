// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_0000000140552790(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x0000000140552790
unsigned long long* sub_000000014050DEF0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014050DEF0
// iblis: differs the same object seen through this vector element

// A callable kept in place or on the heap; the value 1 means empty.
struct Entry_14074C120
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char ab08[0x40];                        // 0x08

    Entry_14074C120(Entry_14074C120&& tOther) 
    {
        tSlot.nValue = 1;
        sub_0000000140552790(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    Entry_14074C120(const Entry_14074C120& tOther) { sub_000000014050DEF0(&tSlot.nValue, &tOther.tSlot.nValue); }
    ~Entry_14074C120()
    {
        if (sub_0000000140064930_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
};

struct Vector_14074C120
{
    Entry_14074C120* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_14074C120* pNew = (Entry_14074C120*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14074C120), 0x10);
            Entry_14074C120* pOut = pNew;
            Entry_14074C120* pEnd = pData + nSize;
            for (Entry_14074C120* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14074C120(static_cast<Entry_14074C120&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14074C120* p = pData; p != pEnd; ++p)
                p->~Entry_14074C120();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_14074C120& EmplaceBack(const Entry_14074C120& tValue);
};

// Appends an element and returns it.
// 0x000000014074C120
Entry_14074C120& Vector_14074C120::EmplaceBack(const Entry_14074C120& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14074C120* pTo = pData + nSize;
    new (pTo) Entry_14074C120(tValue);
    ++nSize;
    return *pTo;
}
