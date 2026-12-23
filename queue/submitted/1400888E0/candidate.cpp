#include <string.h>
#include <utility>
#include "D2R/Allocator.h"
struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140088E90;
void sub_000000014005CDA0(String_140088E90* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// iblis: differs the same string under the name its move uses
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    String_140088E90(String_140088E90&& tOther)
    {

        if (static_cast<long long>(tOther.nCapacity) >= 0)
        {
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFFull;
            tOther.nSize = 0;
            tOther.nCapacity = 0x800000000000000Full;
            tOther.pData = tOther.aBuffer;
            *tOther.pData = 0;
        }
        else
        {
            sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
        }
    }
    ~String_140088E90() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
    String_140088E90& operator=(String_140088E90&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read
};
void sub_0000000140089080(String_140088E90* pFirst, long long nHole, long long nCount, String_140088E90&& tValue, Less tLess);   // 0x0000000140089080
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class T, class L> __forceinline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            T tValue(static_cast<T&&>(pFirst[nHole]));
            sub_0000000140089080(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
}
template<class T, class L> __forceinline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        sub_0000000140089080(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001400888E0
void sub_00000001400888E0(String_140088E90* pFirst, String_140088E90* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
