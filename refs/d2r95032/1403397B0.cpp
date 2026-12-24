// Copies a range of entries, each holding a small vector, into uninitialized storage and returns the end of it.
#include <new>

typedef int Item_1403397B0;

struct Vector_1403397B0
{
    Item_1403397B0* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;
    Item_1403397B0 aInline[5];              // 0x18

    Vector_1403397B0(const Vector_1403397B0& tOther);
};
Vector_1403397B0* sub_000000014024D5D0(Vector_1403397B0* pDest, const Vector_1403397B0* pSource);   // 0x000000014024D5D0
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline Vector_1403397B0::Vector_1403397B0(const Vector_1403397B0& tOther)
{
    nSize = 0;
    pData = aInline;
    nCapacity = 0x8000000000000005ull;
    sub_000000014024D5D0(this, &tOther);
}

struct Key_1403397B0
{
    int nValue;
};

struct Entry_1403397B0
{
    Key_1403397B0 tKey;                     // 0x00
    Vector_1403397B0 tItems;                // 0x08
    int nLast;                              // 0x38
};

// 0x00000001403397B0
Entry_1403397B0* sub_00000001403397B0(const Entry_1403397B0* pFirst, const Entry_1403397B0* pLast, Entry_1403397B0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        ::new (static_cast<void*>(pDest)) Entry_1403397B0(*pFirst);
    return pDest;
}
