// 0x00000001404CE2D0  copies a range of {two ints, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct Array_00000001404CA9E0;
void sub_00000001404CB740(Array_00000001404CA9E0* pThis, const Array_00000001404CA9E0* pOther);   // 0x00000001404CB740

struct Vector_1404CE2D0
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_1404CE2D0(const Vector_1404CE2D0& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_00000001404CB740(reinterpret_cast<Array_00000001404CA9E0*>(this), reinterpret_cast<const Array_00000001404CA9E0*>(&tOther));
    }
};

struct Pair_1404CE2D0
{
    struct { int nFirst; int nSecond; } tKey;                                     // +0x00
    Vector_1404CE2D0 tValue;                         // +0x08
};

// 0x00000001404CE2D0
Pair_1404CE2D0* sub_00000001404CE2D0(const Pair_1404CE2D0* pFirst, const Pair_1404CE2D0* pLast, Pair_1404CE2D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_1404CE2D0(*pFirst);
    return pDest;
}
