// 0x000000014053CB70  copies a range of {two ints, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct Array_0000000140539280;
void sub_0000000140539FE0(Array_0000000140539280* pThis, const Array_0000000140539280* pOther);   // 0x0000000140539FE0

struct Vector_14053CB70
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_14053CB70(const Vector_14053CB70& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_0000000140539FE0(reinterpret_cast<Array_0000000140539280*>(this), reinterpret_cast<const Array_0000000140539280*>(&tOther));
    }
};

struct Pair_14053CB70
{
    struct { int nFirst; int nSecond; } tKey;                                     // +0x00
    Vector_14053CB70 tValue;                         // +0x08
};

// 0x000000014053CB70
Pair_14053CB70* sub_000000014053CB70(const Pair_14053CB70* pFirst, const Pair_14053CB70* pLast, Pair_14053CB70* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_14053CB70(*pFirst);
    return pDest;
}
