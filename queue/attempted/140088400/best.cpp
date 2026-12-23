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
struct String_140088C40;
void sub_0000000140088C40(String_140088C40* pLeft, String_140088C40* pRight);   // 0x0000000140088C40
inline void Swap(String_140088E90& tLeft, String_140088E90& tRight) { sub_0000000140088C40(reinterpret_cast<String_140088C40*>(&tLeft), reinterpret_cast<String_140088C40*>(&tRight)); }
inline int Compare(const String_140088E90& tLeft, const String_140088E90& tRight)
{
    const unsigned long long nRightSize = tRight.nSize;
    const char* const pRight = tRight.pData;
    const char* const pLeft = tLeft.pData;
    const unsigned long long nLeftSize = tLeft.nSize;
    const unsigned long long nShorter = nRightSize >= nLeftSize ? nLeftSize : nRightSize;
    int nResult = 0;
    if (nShorter != 0)
        nResult = memcmp(pLeft, pRight, nShorter);
    if (nResult == 0)
        nResult = static_cast<int>(tLeft.nSize) - static_cast<int>(tRight.nSize);
    return nResult;
}
struct Less
{
    bool operator()(const String_140088E90& tLeft, const String_140088E90& tRight) const { return Compare(tLeft, tRight) < 0; }
};
String_140088E90* sub_0000000140088F50(String_140088E90* p1, String_140088E90* p2, String_140088E90* p3);   // 0x0000000140088F50
inline String_140088E90* Median3(String_140088E90* p1, String_140088E90* p2, String_140088E90* p3, Less tLess) { return sub_0000000140088F50(p1, p2, p3); }
void sub_00000001400888E0(String_140088E90* pFirst, String_140088E90* pLast, Less tLess);   // 0x00000001400888E0
template<class T, class L> inline bool IsEqual(const T& tLeft, const T& tRight, L tLess)
{
    return !tLess(tLeft, tRight) && !tLess(tRight, tLeft);
}
template<class T> inline T* Next(T*& p)
{
    T* const pOld = p;
    ++p;
    return pOld;
}
template<class T, class L> inline void InsertionSort(T* pFirst, T* pLast, L tLess)
{
    if (pLast > pFirst)
    {
        for (T* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            T tValue = static_cast<T&&>(*pNext);
            T* pHole = pNext;
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = static_cast<T&&>(pHole[-1]);
                --pHole;
            }
            *pHole = static_cast<T&&>(tValue);
        }
    }
}

template<class T, class L> inline T* Ninther(T* pFirst, T* pMiddle, T* pLast, L tLess)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    T* const p1 = Median3(pFirst, pFirst + nStep, pFirst + 2 * nStep, tLess);
    T* const p2 = Median3(pMiddle - nStep, pMiddle, pMiddle + nStep, tLess);
    T* const p3 = Median3(pLast - 2 * nStep, pLast - nStep, pLast, tLess);
    return Median3(p1, p2, p3, tLess);
}
template<class T, class L> inline T* FindPivot(T* pFirst, T* pLast, L tLess)
{
    T* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess);
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140088400
void sub_0000000140088400(String_140088E90* pFirst, String_140088E90* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        String_140088E90* const pPivot = pLast - 1;
        String_140088E90* pLeft = pFirst;
        String_140088E90* pRight = pPivot;
        String_140088E90* pLeftEqual = pFirst;
        String_140088E90* pRightEqual = pPivot;
        Swap(*FindPivot(pFirst, pLast, tLess), *pPivot);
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
            Swap(*pLeft, *pRight);
            if (IsEqual(*pLeft, *pPivot, tLess))
                Swap(*Next(pLeftEqual), *pLeft);
            if (IsEqual(*pPivot, *pRight, tLess))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, *pPivot);
        String_140088E90* pBack = pLeft - 1;
        ++pLeft;
        for (String_140088E90* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (String_140088E90* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140088400(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001400888E0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
