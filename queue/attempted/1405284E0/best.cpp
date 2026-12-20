// Appends a pair of strings by moving it in; when the value lives inside the array, it is found again by index
// after the array grows.
typedef unsigned long long U64;

struct String_000000014005D060
{
    char* pData;                                // 0x00
    U64 nSize;                                  // 0x08
    U64 nCapacity : 63;                         // 0x10
    U64 bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

#include <new>

struct Pair
{
    String_000000014005D060 first;              // 0x00
    String_000000014005D060 second;             // 0x28

    Pair(Pair&& o) : first(static_cast<String_000000014005D060&&>(o.first)), second(static_cast<String_000000014005D060&&>(o.second)) {}
};

struct Array
{
    Pair* data;                                 // 0x00
    U64 size;                                   // 0x08
    U64 capacity : 63;                          // 0x10
    U64 notOwned : 1;

    void PushBack(Pair&& value);
};

void sub_00000001404CA750(Array* self, U64 required);   // 0x00000001404CA750

// 0x00000001405284E0
void Array::PushBack(Pair&& value)
{
    Pair* pData = data;
    long long nIndex = &value - pData;
    Pair* pValue = &value;
    U64 nSize = size;
    if (nSize == capacity)
    {
        sub_00000001404CA750(this, capacity + 1);
        nSize = size;
        pData = data;
    }
    Pair* pEnd = &pData[nSize];
    if ((U64)nIndex < nSize)
        pValue = &pData[nIndex];
    ::new (static_cast<void*>(pEnd)) Pair(static_cast<Pair&&>(*pValue));
    ++size;
}
