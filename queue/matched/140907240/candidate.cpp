// 0x0000000140907240  copies a range of {int, vector} pairs into uninitialized storage, returns the end of the destination
#include <new>


struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050

struct Vector_140907240
{
    void* pFirst;                                    // +0x00
    void* pLast;                                     // +0x08
    void* pEnd;                                      // +0x10

    Vector_140907240(const Vector_140907240& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        sub_0000000140510050(reinterpret_cast<Array_140510050*>(this), (Array_140510050*)(reinterpret_cast<const Array_140510050*>(&tOther)));
    }
};

struct Pair_140907240
{
    int nKey;                                        // +0x00
    Vector_140907240 tValue;                         // +0x08
};

// 0x0000000140907240
Pair_140907240* sub_0000000140907240(const Pair_140907240* pFirst, const Pair_140907240* pLast, Pair_140907240* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Pair_140907240(*pFirst);
    return pDest;
}
