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
        // non-original: held in a one-member struct, which gives the original's register choice
        struct { char* p; } tText = { tOther.pData };
        if (static_cast<long long>(tOther.nCapacity) >= 0)
        {
            pData = tText.p;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFFull;
            tOther.pData = tOther.aBuffer;
            tOther.nSize = 0;
            tOther.nCapacity = 0x800000000000000Full;
            *tOther.pData = 0;
        }
        else
        {
            sub_000000014005CDA0(this, tText.p, tOther.nSize);
        }
    }
    ~String_140088E90() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
    String_140088E90& operator=(String_140088E90&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct String_140088C40;
void sub_0000000140088C40(String_140088C40* pLeft, String_140088C40* pRight);   // 0x0000000140088C40
inline void SwapText(String_140088E90& tLeft, String_140088E90& tRight) { sub_0000000140088C40(reinterpret_cast<String_140088C40*>(&tLeft), reinterpret_cast<String_140088C40*>(&tRight)); }
inline int Compare(const String_140088E90& tLeft, const String_140088E90& tRight)
{
    const unsigned long long nRightSize = tRight.nSize;
    const unsigned long long nLeftSize = tLeft.nSize;
    const unsigned long long nShorter = nRightSize >= nLeftSize ? nLeftSize : nRightSize;
    int nResult = 0;
    if (nShorter != 0)
        nResult = memcmp(tLeft.pData, tRight.pData, nShorter);
    if (nResult == 0)
        nResult = static_cast<int>(tLeft.nSize - tRight.nSize);
    return nResult;
}
// An iterator over an array of pointers to strings: what it refers to is the string itself.
struct Iterator
{
    String_140088E90** ppString;            // 0x00

    Iterator(String_140088E90** pp) : ppString(pp) {}
    String_140088E90& operator*() const { return **ppString; }
    String_140088E90& operator[](long long n) const { return *ppString[n]; }
    Iterator& operator++() { ++ppString; return *this; }
    Iterator& operator--() { --ppString; return *this; }
    Iterator operator+(long long n) const { Iterator t(ppString); t.ppString += n; return t; }
    Iterator operator-(long long n) const { Iterator t(ppString); t.ppString -= n; return t; }
    long long operator-(const Iterator& tOther) const { return ppString - tOther.ppString; }
    bool operator==(const Iterator& tOther) const { return ppString == tOther.ppString; }
    bool operator!=(const Iterator& tOther) const { return ppString != tOther.ppString; }
    bool operator<(const Iterator& tOther) const { return ppString < tOther.ppString; }
    bool operator>(const Iterator& tOther) const { return ppString > tOther.ppString; }
    bool operator>=(const Iterator& tOther) const { return ppString >= tOther.ppString; }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    bool operator()(const String_140088E90& tLeft, const String_140088E90& tRight) const { return Compare(tLeft, tRight) < 0; }
};
Iterator sub_00000001414F0E30(Iterator p1, Iterator p2, Iterator p3);   // 0x00000001414F0E30
inline Iterator Median3(Iterator p1, Iterator p2, Iterator p3, Less tLess) { return sub_00000001414F0E30(p1, p2, p3); }
void sub_00000001414F0BF0(Iterator pFirst, Iterator pLast, Less tLess);   // 0x00000001414F0BF0
template<class T, class L> inline bool IsEqual(const T& tLeft, const T& tRight, L tLess)
{
    return !tLess(tLeft, tRight) && !tLess(tRight, tLeft);
}
inline void SwapAt(Iterator p1, Iterator p2) { SwapText(*p1, *p2); }
template<class I> inline I Next(I& p)
{
    const I pOld = p;
    ++p;
    return pOld;
}
template<class I, class L> inline void InsertionSort(I pFirst, I pLast, L tLess)
{
    if (pLast > pFirst)
    {
        for (I pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            String_140088E90 tValue = static_cast<String_140088E90&&>(*pNext);
            I pHole = pNext;
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = static_cast<String_140088E90&&>(pHole[-1]);
                --pHole;
            }
            *pHole = static_cast<String_140088E90&&>(tValue);
        }
    }
}

inline Iterator Ninther(String_140088E90** pFirst, String_140088E90** pMiddle, String_140088E90** pLast, Less tLess)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Iterator p1 = Median3(pFirst, pFirst + nStep, pFirst + 2 * nStep, tLess);
    const Iterator p2 = Median3(pMiddle - nStep, pMiddle, pMiddle + nStep, tLess);
    const Iterator p3 = Median3(pLast - 2 * nStep, pLast - nStep, pLast, tLess);
    return Median3(p1, p2, p3, tLess);
}
inline Iterator FindPivot(Iterator pFirst, Iterator pLast, Less tLess)
{
    const Iterator pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst.ppString, pMiddle.ppString, pLast.ppString, tLess);
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x00000001414F0690
void sub_00000001414F0690(Iterator pFirst, Iterator pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        const Iterator pPivot = pLast - 1;
        Iterator pLeft = pFirst;
        Iterator pRight = pPivot;
        Iterator pLeftEqual = pFirst;
        Iterator pRightEqual = pPivot;
        SwapAt(FindPivot(pFirst, pLast, tLess), pPivot);
        for (;;)
        {
            while (tLess(*pLeft, *pPivot))
                ++pLeft;
            do
            {
                --pRight;
            } while (tLess(*pPivot, *pRight) && pRight != pFirst);
            if (pLeft >= pRight)
                break;
            SwapAt(pLeft, pRight);
            if (IsEqual(*pLeft, *pPivot, tLess))
                SwapAt(Next(pLeftEqual), pLeft);
            if (IsEqual(*pPivot, *pRight, tLess))
                SwapAt(pRight, --pRightEqual);
            ++pLeft;
        }
        SwapAt(pLeft, pPivot);
        Iterator pBack = pLeft - 1;
        ++pLeft;
        for (Iterator p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            SwapAt(p, pBack);
        for (Iterator p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            SwapAt(pLeft, p);
        nDepth >>= 1;
        sub_00000001414F0690(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001414F0BF0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
