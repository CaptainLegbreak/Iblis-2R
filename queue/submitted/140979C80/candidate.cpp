// 0x0000000140979C80  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct SmallArray_140839220;
void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60

struct Vector_140979C80
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_140979C80(const Vector_140979C80& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_000000014057EA60(reinterpret_cast<SmallArray_140839220*>(this), reinterpret_cast<const SmallArray_140839220*>(&tOther));
    }
};

struct Pair_140979C80
{
    int nKey;                                        // +0x00
    Vector_140979C80 tValue;                         // +0x08
};

// 0x0000000140979C80
Pair_140979C80* sub_0000000140979C80(const Pair_140979C80* pFirst, const Pair_140979C80* pLast, Pair_140979C80* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_140979C80(*pFirst);
    return pDest;
}
