// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_1409E9210 { unsigned long long aWords[1]; };

template <int N> struct SmallVector_1409E9210;
struct Vector_1409E9210
{
    Item_1409E9210* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bBorrowed : 1;

    Vector_1409E9210(const Vector_1409E9210& tOther);
};
Vector_1409E9210* sub_00000001409E9950(Vector_1409E9210* pDest, const Vector_1409E9210* pSource);   // 0x00000001409E9950
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_1409E9210::Vector_1409E9210(const Vector_1409E9210& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bBorrowed(0)
{
    sub_00000001409E9950(this, &tOther);
}

struct Entry_1409E9210
{
    unsigned long long nKey;                        // 0x00
    int nValue;                                     // 0x08
    Vector_1409E9210 tItems;                        // 0x10
};

// 0x00000001409E9210
Entry_1409E9210* sub_00000001409E9210(const Entry_1409E9210* pFirst, const Entry_1409E9210* pLast, Entry_1409E9210* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_1409E9210(*pFirst);
    return pDest;
}
