// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_140A5BF00 { unsigned long long aWords[1]; };

template <int N> struct SmallVector_140A5BF00;
struct Vector_140A5BF00
{
    Item_140A5BF00* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bBorrowed : 1;

    Vector_140A5BF00(const Vector_140A5BF00& tOther);
};
Vector_140A5BF00* sub_0000000140A5C640(Vector_140A5BF00* pDest, const Vector_140A5BF00* pSource);   // 0x0000000140A5C640
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_140A5BF00::Vector_140A5BF00(const Vector_140A5BF00& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bBorrowed(0)
{
    sub_0000000140A5C640(this, &tOther);
}

struct Entry_140A5BF00
{
    unsigned long long nKey;                        // 0x00
    int nValue;                                     // 0x08
    Vector_140A5BF00 tItems;                        // 0x10
};

// 0x0000000140A5BF00
Entry_140A5BF00* sub_0000000140A5BF00(const Entry_140A5BF00* pFirst, const Entry_140A5BF00* pLast, Entry_140A5BF00* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_140A5BF00(*pFirst);
    return pDest;
}
