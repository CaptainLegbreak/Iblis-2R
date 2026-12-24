#include <string.h>
#include <utility>
#include "D2R/Allocator.h"
struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14007A040;
void sub_000000014005CDB0(String_14007A040* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// iblis: differs the same string under the name its move uses
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    String_14007A040(String_14007A040&& tOther)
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
            sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
        }
    }
    ~String_14007A040() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140B3AC60()->Free(pText); } }
    String_14007A040& operator=(String_14007A040&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read
};
void sub_000000014007A230(String_14007A040* pFirst, long long nHole, long long nCount, String_14007A040&& tValue, Less tLess);   // 0x000000014007A230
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
            sub_000000014007A230(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        sub_000000014007A230(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140079A90
void sub_0000000140079A90(String_14007A040* pFirst, String_14007A040* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
