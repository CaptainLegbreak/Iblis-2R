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


template <class T> struct Field_140C525B0
{
    T tValue;
    bool bHasValue;

    Field_140C525B0(const Field_140C525B0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
};

struct String_140C525B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140C525B0(String_140C525B0&& o);   // 0x000000014008D9D0
};

struct Value_140C525B0
{
    unsigned long long n000;                // 0x000
    String_140C525B0 t008;                          // 0x008
    Field_140C525B0<unsigned long long> t120;       // 0x120

    Value_140C525B0(Value_140C525B0&& o) : n000(o.n000), t008(static_cast<String_140C525B0&&>(o.t008)), t120(o.t120) {}
};
struct Entry_140C525B0
{
    union { Value_140C525B0 tValue; };
    bool bHasValue;

    Entry_140C525B0(Entry_140C525B0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Value_140C525B0(static_cast<Value_140C525B0&&>(o.tValue));
    }
    ~Entry_140C525B0();   // 0x0000000140C0B260
};

struct Vector_140C525B0
{
    Entry_140C525B0* pData;                         // 0x00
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
            Entry_140C525B0* pNew = (Entry_140C525B0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C525B0), 8);
            Entry_140C525B0* pOut = pNew;
            Entry_140C525B0* pEnd = pData + nSize;
            for (Entry_140C525B0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C525B0(static_cast<Entry_140C525B0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C525B0* p = pData; p != pEnd; ++p)
                p->~Entry_140C525B0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140C525B0& EmplaceBack(Entry_140C525B0&& tValue);
};

// Appends an element and returns it.
// 0x0000000140C525B0
Entry_140C525B0& Vector_140C525B0::EmplaceBack(Entry_140C525B0&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C525B0* pTo = pData + nSize;
    new (pTo) Entry_140C525B0(static_cast<Entry_140C525B0&&>(tValue));
    ++nSize;
    return *pTo;
}
