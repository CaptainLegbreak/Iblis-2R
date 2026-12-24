// 0x0000000140939710  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct Array_1401A97E0;
void sub_00000001401A97E0(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0

struct Vector_140939710
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_140939710(const Vector_140939710& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_00000001401A97E0(reinterpret_cast<Array_1401A97E0*>(this), reinterpret_cast<Array_1401A97E0*>(const_cast<Vector_140939710*>(&tOther)));
    }
};

struct Pair_140939710
{
    int nKey;                                        // +0x00
    Vector_140939710 tValue;                         // +0x08
};

// 0x0000000140939710
Pair_140939710* sub_0000000140939710(const Pair_140939710* pFirst, const Pair_140939710* pLast, Pair_140939710* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_140939710(*pFirst);
    return pDest;
}
