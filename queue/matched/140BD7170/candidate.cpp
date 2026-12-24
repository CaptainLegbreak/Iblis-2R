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


template <class T> struct Field_140BD7170
{
    T tValue;
    bool bHasValue;

    Field_140BD7170(const Field_140BD7170& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
};

struct String_140BD7170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140BD7170(String_140BD7170&& o);   // 0x000000014007E2E0
};

struct Value_140BD7170
{
    unsigned long long n000;                // 0x000
    String_140BD7170 t008;                          // 0x008
    Field_140BD7170<unsigned long long> t120;       // 0x120

    Value_140BD7170(Value_140BD7170&& o) : n000(o.n000), t008(static_cast<String_140BD7170&&>(o.t008)), t120(o.t120) {}
};
struct Entry_140BD7170
{
    union { Value_140BD7170 tValue; };
    bool bHasValue;

    Entry_140BD7170(Entry_140BD7170&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Value_140BD7170(static_cast<Value_140BD7170&&>(o.tValue));
    }
    ~Entry_140BD7170();   // 0x0000000140B90590
};

struct Vector_140BD7170
{
    Entry_140BD7170* pData;                         // 0x00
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
            Entry_140BD7170* pNew = (Entry_140BD7170*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BD7170), 8);
            Entry_140BD7170* pOut = pNew;
            Entry_140BD7170* pEnd = pData + nSize;
            for (Entry_140BD7170* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140BD7170(static_cast<Entry_140BD7170&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BD7170* p = pData; p != pEnd; ++p)
                p->~Entry_140BD7170();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140BD7170& EmplaceBack(Entry_140BD7170&& tValue);
};

// Appends an element and returns it.
// 0x0000000140BD7170
Entry_140BD7170& Vector_140BD7170::EmplaceBack(Entry_140BD7170&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140BD7170* pTo = pData + nSize;
    new (pTo) Entry_140BD7170(static_cast<Entry_140BD7170&&>(tValue));
    ++nSize;
    return *pTo;
}
