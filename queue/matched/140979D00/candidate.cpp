// 0x0000000140979D00  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct D2TxtRowVector;
struct Array_140267810;
void D2TxtRowVector_MoveFrom(Array_140267810* pThis, Array_140267810* pOther);   // 0x0000000140267810

struct Vector_140979D00
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_140979D00(const Vector_140979D00& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        D2TxtRowVector_MoveFrom((Array_140267810*)(reinterpret_cast<D2TxtRowVector*>(this)), (Array_140267810*)(reinterpret_cast<D2TxtRowVector*>(const_cast<Vector_140979D00*>(&tOther))));
    }
};

struct Pair_140979D00
{
    int nKey;                                        // +0x00
    Vector_140979D00 tValue;                         // +0x08
};

// 0x0000000140979D00
Pair_140979D00* sub_0000000140979D00(const Pair_140979D00* pFirst, const Pair_140979D00* pLast, Pair_140979D00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_140979D00(*pFirst);
    return pDest;
}
