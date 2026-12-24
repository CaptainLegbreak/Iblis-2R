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
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;          // pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    String_14007A040(String_14007A040&& tOther)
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
            sub_000000014005CDB0(this, pText, tOther.nSize);
        }
    }
    ~String_14007A040() { if (!bLocal) { char* pText = pData; sub_0000000140B3AC60()->Free(pText); } }
    String_14007A040& operator=(String_14007A040&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
// An iterator over an array of pointers to strings: what it refers to is the string itself.
struct Iterator
{
    String_14007A040** ppString;            // 0x00

    Iterator(String_14007A040** pp) : ppString(pp) {}

    String_14007A040& operator*() const { return **ppString; }
    String_14007A040& operator[](long long n) const { return *ppString[n]; }
    Iterator& operator--() { --ppString; return *this; }
    long long operator-(const Iterator& tOther) const { return ppString - tOther.ppString; }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read
};
void sub_0000000141462960(Iterator pFirst, long long nHole, long long nCount, String_14007A040&& tValue, Less tLess);   // 0x0000000141462960
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class I, class L> __forceinline void MakeHeap(I pFirst, I pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            String_14007A040 tValue(static_cast<String_14007A040&&>(pFirst[nHole]));
            sub_0000000141462960(pFirst, nHole, nCount, static_cast<String_14007A040&&>(tValue), tLess);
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
        String_14007A040 tValue(static_cast<String_14007A040&&>(*pLast));
        *pLast = static_cast<String_14007A040&&>(*pFirst);
        sub_0000000141462960(pFirst, 0, pLast - pFirst, static_cast<String_14007A040&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001414625C0
void sub_00000001414625C0(Iterator pFirst, Iterator pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
