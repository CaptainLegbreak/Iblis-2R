#include <new>
struct Record_1407B9060
{
    Record_1407B9060& Assign(Record_1407B9060& tOther);   // 0x00000001407B9060
};
struct Object_140658140;
void sub_0000000140658140(Object_140658140* pThis);   // 0x0000000140658140
struct Record_1407B8F80
{
    char aBytes[0x258];

    Record_1407B8F80(Record_1407B8F80&& tOther);   // 0x00000001407B8F80
    ~Record_1407B8F80() { sub_0000000140658140(reinterpret_cast<Object_140658140*>(this)); }
    Record_1407B8F80& operator=(Record_1407B8F80&& tOther)
    {
        reinterpret_cast<Record_1407B9060*>(this)->Assign(reinterpret_cast<Record_1407B9060&>(tOther));
        return *this;
    }
};
template<class T> inline void Swap(T& tLeft, T& tRight)
{
    T tOld(static_cast<T&&>(tLeft));
    tLeft = static_cast<T&&>(tRight);
    tRight = static_cast<T&&>(tOld);
}
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}

    bool IsLess(const long long& a, const long long& b);   // 0x00000001407B8C10
    bool operator()(const Record_1407B8F80& tLeft, const Record_1407B8F80& tRight) { return static_cast<Less*>(nullptr)->IsLess(reinterpret_cast<const long long&>(tLeft), reinterpret_cast<const long long&>(tRight)); }
};
const long long& sub_00000001407B9460(const long long& a, const long long& b, const long long& c, Less tLess);   // 0x00000001407B9460
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline Record_1407B8F80* Median3(Record_1407B8F80* p1, Record_1407B8F80* p2, Record_1407B8F80* p3, Less tLess)
{
    return reinterpret_cast<Record_1407B8F80*>(const_cast<long long*>(&sub_00000001407B9460(reinterpret_cast<const long long&>(*p1), reinterpret_cast<const long long&>(*p2), reinterpret_cast<const long long&>(*p3), tLess)));
}
void sub_00000001407B8D40(Record_1407B8F80* pFirst, Record_1407B8F80* pLast, Less tLess);   // 0x00000001407B8D40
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
            T* pHole = pNext;
            T tValue(static_cast<T&&>(*pNext));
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
// 0x00000001407B8710
void sub_00000001407B8710(Record_1407B8F80* pFirst, Record_1407B8F80* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Record_1407B8F80* const pPivot = pLast - 1;
        Record_1407B8F80* pLeft = pFirst;
        Record_1407B8F80* pRight = pPivot;
        Record_1407B8F80* pLeftEqual = pFirst;
        Record_1407B8F80* pRightEqual = pPivot;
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
            if (!tLess(*pLeft, *pPivot) && !tLess(*pPivot, *pLeft))
                Swap(*Next(pLeftEqual), *pLeft);
            if (!tLess(*pPivot, *pRight) && !tLess(*pRight, *pPivot))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, *pPivot);
        Record_1407B8F80* pBack = pLeft - 1;
        ++pLeft;
        for (Record_1407B8F80* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Record_1407B8F80* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001407B8710(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001407B8D40(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
