// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

struct Item_14090E520 { unsigned long long aWords[1]; };

template <int N> struct SmallVector_14090E520;
struct Vector_14090E520
{
    Item_14090E520* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;
    Item_14090E520 aInline[4];                     // 0x18

    Vector_14090E520(const Vector_14090E520& tOther);
};
Vector_14090E520* sub_000000014090E390(Vector_14090E520* pDest, const Vector_14090E520* pSource);   // 0x000000014090E390
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_14090E520::Vector_14090E520(const Vector_14090E520& tOther)
{
    nSize = 0;
    pData = aInline;
    nCapacity = 0x8000000000000004ull;
    sub_000000014090E390(this, &tOther);
}

struct Key_14090E520
{
    int nValue; Key_14090E520(const Key_14090E520& t) : nValue(t.nValue) {}
};

struct Entry_14090E520
{
    Key_14090E520 tKey;                                            // 0x00
    Vector_14090E520 tItems;                        // 0x08
};

// 0x000000014090E520
Entry_14090E520* sub_000000014090E520(const Entry_14090E520* pFirst, const Entry_14090E520* pLast, Entry_14090E520* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_14090E520(*pFirst);
    return pDest;
}
