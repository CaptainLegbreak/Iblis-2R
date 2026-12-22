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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14139A8C0;
String_14139A8C0* sub_000000014005CDA0(String_14139A8C0* pTo, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs the same object seen through this vector element

struct String_14139A8C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_14139A8C0(String_14139A8C0&& tOther);   // 0x000000014005D060
    __forceinline String_14139A8C0(const String_14139A8C0& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
};

struct ArrayData_14139A8C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct Array_14139A8C0 : ArrayData_14139A8C0
{
    __forceinline Array_14139A8C0(const Array_14139A8C0& tOther) : ArrayData_14139A8C0() { Assign(&tOther); }
    void Assign(const Array_14139A8C0* pOther);   // 0x000000014081C560
};

struct Entry_14139AE10
{
    String_14139A8C0 t00;                           // 0x00
    Array_14139A8C0 t28;                            // 0x28

    __forceinline Entry_14139AE10(Entry_14139AE10&& o) : t00(static_cast<String_14139A8C0&&>(o.t00)), t28(o.t28) {}
    __forceinline Entry_14139AE10(const Entry_14139AE10& o) : t00(o.t00), t28(o.t28) {}
};
void sub_000000014139AE10(Entry_14139AE10* pFirst, Entry_14139AE10* pLast);   // 0x000000014139AE10

struct Vector_14139A8C0
{
    Entry_14139AE10* pData;                         // 0x00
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
            Entry_14139AE10* pNew = (Entry_14139AE10*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14139AE10), 0x10);
            Entry_14139AE10* pOut = pNew;
            Entry_14139AE10* pEnd = pData + nSize;
            for (Entry_14139AE10* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14139AE10(static_cast<Entry_14139AE10&&>(*p));
            sub_000000014139AE10(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14139AE10& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014139A8C0
void Vector_14139A8C0::PushBack(const Entry_14139AE10& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14139AE10* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14139AE10(static_cast<const Entry_14139AE10&>(pData[nIndex]));
    else
        new (pTo) Entry_14139AE10(tValue);
    ++nSize;
}
