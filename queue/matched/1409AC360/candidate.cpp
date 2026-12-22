// 0x00000001409AC360  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct SmallVector_14059E590;
void sub_00000001401EBDB0(SmallVector_14059E590* pThis, SmallVector_14059E590* pOther);   // 0x00000001401EBDB0

struct Vector_1409AC360
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_1409AC360(const Vector_1409AC360& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_00000001401EBDB0(reinterpret_cast<SmallVector_14059E590*>(this), reinterpret_cast<SmallVector_14059E590*>(const_cast<Vector_1409AC360*>(&tOther)));
    }
};

struct Pair_1409AC360
{
    int nKey;                                        // +0x00
    Vector_1409AC360 tValue;                         // +0x08
};

// 0x00000001409AC360
Pair_1409AC360* sub_00000001409AC360(const Pair_1409AC360* pFirst, const Pair_1409AC360* pLast, Pair_1409AC360* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_1409AC360(*pFirst);
    return pDest;
}
