// 0x00000001409072C0  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct D2TxtRowVector;
struct Array_140220930;
void D2TxtRowVector_MoveFrom(Array_140220930* pThis, Array_140220930* pOther);   // 0x0000000140220930

struct Vector_1409072C0
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_1409072C0(const Vector_1409072C0& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        D2TxtRowVector_MoveFrom((Array_140220930*)(reinterpret_cast<D2TxtRowVector*>(this)), (Array_140220930*)(reinterpret_cast<D2TxtRowVector*>(const_cast<Vector_1409072C0*>(&tOther))));
    }
};

struct Pair_1409072C0
{
    int nKey;                                        // +0x00
    Vector_1409072C0 tValue;                         // +0x08
};

// 0x00000001409072C0
Pair_1409072C0* sub_00000001409072C0(const Pair_1409072C0* pFirst, const Pair_1409072C0* pLast, Pair_1409072C0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_1409072C0(*pFirst);
    return pDest;
}
