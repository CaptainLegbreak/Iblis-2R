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

struct String_14130BA60;
String_14130BA60* sub_000000014005CDB0(String_14130BA60* pTo, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs the same object seen through this vector element

struct String_14130BA60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_14130BA60(String_14130BA60&& tOther);   // 0x000000014005D040
    __forceinline String_14130BA60(const String_14130BA60& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
};

struct ArrayData_14130BA60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct Array_14130BA60 : ArrayData_14130BA60
{
    __forceinline Array_14130BA60(const Array_14130BA60& tOther) : ArrayData_14130BA60() { Assign(&tOther); }
    void Assign(const Array_14130BA60* pOther);   // 0x00000001407AB440
};

struct Entry_14130BFB0
{
    String_14130BA60 t00;                           // 0x00
    Array_14130BA60 t28;                            // 0x28

    __forceinline Entry_14130BFB0(Entry_14130BFB0&& o) : t00(static_cast<String_14130BA60&&>(o.t00)), t28(o.t28) {}
    __forceinline Entry_14130BFB0(const Entry_14130BFB0& o) : t00(o.t00), t28(o.t28) {}
};
void sub_000000014130BFB0(Entry_14130BFB0* pFirst, Entry_14130BFB0* pLast);   // 0x000000014130BFB0

struct Vector_14130BA60
{
    Entry_14130BFB0* pData;                         // 0x00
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
            Entry_14130BFB0* pNew = (Entry_14130BFB0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14130BFB0), 0x10);
            Entry_14130BFB0* pOut = pNew;
            Entry_14130BFB0* pEnd = pData + nSize;
            for (Entry_14130BFB0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14130BFB0(static_cast<Entry_14130BFB0&&>(*p));
            sub_000000014130BFB0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14130BFB0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014130BA60
void Vector_14130BA60::PushBack(const Entry_14130BFB0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14130BFB0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14130BFB0(static_cast<const Entry_14130BFB0&>(pData[nIndex]));
    else
        new (pTo) Entry_14130BFB0(tValue);
    ++nSize;
}
