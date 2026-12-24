// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_1408871C0 { unsigned long long aWords[2]; };

template <int N> struct SmallVector_1408871C0;
struct Vector_1408871C0
{
    Item_1408871C0* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;
    Item_1408871C0 aInline[4];                     // 0x18

    Vector_1408871C0(const Vector_1408871C0& tOther);
};
Vector_1408871C0* sub_0000000140510310(Vector_1408871C0* pDest, const Vector_1408871C0* pSource);   // 0x0000000140510310
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_1408871C0::Vector_1408871C0(const Vector_1408871C0& tOther)
{
    nSize = 0;
    pData = aInline;
    nCapacity = 0x8000000000000004ull;
    sub_0000000140510310(this, &tOther);
}

struct Key_1408871C0
{
    int nValue;
};

struct Entry_140886F30
{
    Key_1408871C0 tKey;                                            // 0x00
    Vector_1408871C0 tItems;                        // 0x08
};

// 0x00000001408871C0
Entry_140886F30* sub_00000001408871C0(const Entry_140886F30* pFirst, const Entry_140886F30* pLast, Entry_140886F30* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_140886F30(*pFirst);
    return pDest;
}
