// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_1408F85B0 { unsigned long long aWords[2]; };

template <int N> struct SmallVector_1408F85B0;
struct Vector_1408F85B0
{
    Item_1408F85B0* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;
    Item_1408F85B0 aInline[4];                     // 0x18

    Vector_1408F85B0(const Vector_1408F85B0& tOther);
};
Vector_1408F85B0* sub_000000014057ED20(Vector_1408F85B0* pDest, const Vector_1408F85B0* pSource);   // 0x000000014057ED20
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_1408F85B0::Vector_1408F85B0(const Vector_1408F85B0& tOther)
{
    nSize = 0;
    pData = aInline;
    nCapacity = 0x8000000000000004ull;
    sub_000000014057ED20(this, &tOther);
}

struct Key_1408F85B0
{
    int nValue;
};

struct Entry_1408F8320
{
    Key_1408F85B0 tKey;                                            // 0x00
    Vector_1408F85B0 tItems;                        // 0x08
};

// 0x00000001408F85B0
Entry_1408F8320* sub_00000001408F85B0(const Entry_1408F8320* pFirst, const Entry_1408F8320* pLast, Entry_1408F8320* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_1408F8320(*pFirst);
    return pDest;
}
