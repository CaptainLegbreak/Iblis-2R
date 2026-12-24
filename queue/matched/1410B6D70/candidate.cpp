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
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs the same object seen through this vector element
void sub_000000014006E5A0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006E5A0
// iblis: differs the same object seen through this vector element

// A callable kept in place or on the heap; the value 1 means empty.
struct Entry_1410B6D70
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char ab08[0x20];                        // 0x08

    Entry_1410B6D70(Entry_1410B6D70&& tOther) 
    {
        tSlot.nValue = 1;
        sub_000000014007FF80(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    Entry_1410B6D70(const Entry_1410B6D70& tOther) 
    {
        tSlot.nValue = 1;
        sub_000000014006E5A0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    ~Entry_1410B6D70()
    {
        if (sub_0000000140064930_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
};

struct Vector_1410B6D70
{
    Entry_1410B6D70* pData;                         // 0x00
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
            Entry_1410B6D70* pNew = (Entry_1410B6D70*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1410B6D70), 0x10);
            Entry_1410B6D70* pOut = pNew;
            Entry_1410B6D70* pEnd = pData + nSize;
            for (Entry_1410B6D70* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1410B6D70(static_cast<Entry_1410B6D70&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1410B6D70* p = pData; p != pEnd; ++p)
                p->~Entry_1410B6D70();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1410B6D70& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001410B6D70
void Vector_1410B6D70::PushBack(const Entry_1410B6D70& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    new (pData + nSize) Entry_1410B6D70(nIndex < nSize ? pData[nIndex] : tValue);
    ++nSize;
}
