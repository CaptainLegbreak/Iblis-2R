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

struct Array_140084210
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140084210() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    Array_140084210(Array_140084210&& tOther) : Array_140084210() { Assign(&tOther); }
    void Assign(Array_140084210* pOther);   // 0x0000000140085440
};

struct String_140084210
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140084210(String_140084210&& tOther);   // 0x000000014005D040
};

struct Entry_140084210
{
    Array_140084210 t00;                            // 0x00
    String_140084210 t18;                           // 0x18

    Entry_140084210(Entry_140084210&& o) : t00(static_cast<Array_140084210&&>(o.t00)), t18(static_cast<String_140084210&&>(o.t18)) {}
    ~Entry_140084210();   // 0x0000000140083490
};

struct Vector_140084210
{
    Entry_140084210* pData;                         // 0x00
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
            Entry_140084210* pNew = (Entry_140084210*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140084210), 0x10);
            Entry_140084210* pOut = pNew;
            Entry_140084210* pEnd = pData + nSize;
            for (Entry_140084210* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140084210(static_cast<Entry_140084210&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140084210* p = pData; p != pEnd; ++p)
                p->~Entry_140084210();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_140084210&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140084210
void Vector_140084210::PushBack(Entry_140084210&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140084210* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140084210(static_cast<Entry_140084210&&>(pData[nIndex]));
    else
        new (pTo) Entry_140084210(static_cast<Entry_140084210&&>(tValue));
    ++nSize;
}
