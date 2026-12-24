// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_14089CF00 { unsigned long long aWords[1]; };

template <int N> struct SmallVector_14089CF00;
struct Vector_14089CF00
{
    Item_14089CF00* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;
    Item_14089CF00 aInline[4];                     // 0x18

    Vector_14089CF00(const Vector_14089CF00& tOther);
};
Vector_14089CF00* sub_000000014089CD70(Vector_14089CF00* pDest, const Vector_14089CF00* pSource);   // 0x000000014089CD70
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_14089CF00::Vector_14089CF00(const Vector_14089CF00& tOther)
{
    nSize = 0;
    pData = aInline;
    nCapacity = 0x8000000000000004ull;
    sub_000000014089CD70(this, &tOther);
}

struct Key_14089CF00
{
    int nValue; Key_14089CF00(const Key_14089CF00& t) : nValue(t.nValue) {}
};

struct Entry_14089CF00
{
    Key_14089CF00 tKey;                                            // 0x00
    Vector_14089CF00 tItems;                        // 0x08
};

// 0x000000014089CF00
Entry_14089CF00* sub_000000014089CF00(const Entry_14089CF00* pFirst, const Entry_14089CF00* pLast, Entry_14089CF00* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_14089CF00(*pFirst);
    return pDest;
}
