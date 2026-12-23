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
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;          // pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    String_140088E90(String_140088E90&& tOther)
    {
        struct W_pText_0 { char* v; }; W_pText_0 w_pText; w_pText.v = tOther.pData; char*& pText = w_pText.v;
        if (!tOther.bLocal)
        {
            bLocal = 0;
            pData = pText;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = tOther.aBuffer;
            tOther.nSize = 0;
            tOther.nCapacity = 15;
            tOther.bLocal = 1;
            *tOther.pData = 0;
        }
        else
        {
            sub_000000014005CDA0(this, pText, tOther.nSize);
        }
    }
    ~String_140088E90() { if (!bLocal) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
    String_140088E90& operator=(String_140088E90&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
// An iterator over an array of pointers to strings: what it refers to is the string itself.
struct Iterator
{
    String_140088E90** ppString;            // 0x00

    Iterator(String_140088E90** pp) : ppString(pp) {}

    String_140088E90& operator*() const { return **ppString; }
    String_140088E90& operator[](long long n) const { return *ppString[n]; }
    Iterator& operator--() { --ppString; return *this; }
    long long operator-(const Iterator& tOther) const { return ppString - tOther.ppString; }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read
};
void sub_00000001414F0F90(Iterator pFirst, long long nHole, long long nCount, String_140088E90&& tValue, Less tLess);   // 0x00000001414F0F90
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class I, class L> __forceinline void MakeHeap(I pFirst, I pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            String_140088E90 tValue(static_cast<String_140088E90&&>(pFirst[nHole]));
            sub_00000001414F0F90(pFirst, nHole, nCount, static_cast<String_140088E90&&>(tValue), tLess);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
}
template<class I, class L> __forceinline void SortHeap(I pFirst, I pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        String_140088E90 tValue(static_cast<String_140088E90&&>(*pLast));
        *pLast = static_cast<String_140088E90&&>(*pFirst);
        sub_00000001414F0F90(pFirst, 0, pLast - pFirst, static_cast<String_140088E90&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001414F0BF0
void sub_00000001414F0BF0(Iterator pFirst, Iterator pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
