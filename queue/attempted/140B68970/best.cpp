typedef int Index;
struct Predicate { unsigned long long value; };
__declspec(noalias) bool sub_0000000140B67310(const Predicate* pLess, int nLeft, int nRight);   // 0x0000000140B67310
struct Less : Predicate
{
    bool operator()(const Index& nLeft, const Index& nRight) const { return sub_0000000140B67310(this, nLeft, nRight); }
};
const int& sub_0000000140B68F20(const int& n1, const int& n2, const int& n3, Predicate tLess);   // 0x0000000140B68F20
inline Index* Median3(Index* p1, Index* p2, Index* p3, Less tLess) { return const_cast<Index*>(&sub_0000000140B68F20(*p1, *p2, *p3, tLess)); }
void sub_0000000140B68D30(Index* pFirst, Index* pLast, Less tLess);   // 0x0000000140B68D30
template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
template<class T> inline T* Next(T*& p)
{
    T* const pOld = p;
    ++p;
    return pOld;
}
template<class T, class L> inline void InsertionSort(T* pFirst, T* pLast, L tLess)
{
    {
        for (T* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            const T tValue = *pNext;
            T* pHole = pNext;
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = pHole[-1];
                --pHole;
            }
            *pHole = tValue;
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
// 0x0000000140B68970
void sub_0000000140B68970(Index* pFirst, Index* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Index* pLeft = pFirst;
        Index* pRight = pLast - 1;
        Index* pLeftEqual = pFirst;
        Index* pRightEqual = pLast - 1;
        Swap(*FindPivot(pFirst, pLast, tLess), pLast[-1]);
        for (;;)
        {
            while (tLess(*pLeft, pLast[-1]))
                ++pLeft;
            do
            {
                --pRight;
            } while (tLess(pLast[-1], *pRight) && pRight != pFirst);
            if (pLeft >= pRight)
                break;
            Swap(*pLeft, *pRight);
            if (!tLess(*pLeft, pLast[-1]) && !tLess(pLast[-1], *pLeft))
                Swap(*Next(pLeftEqual), *pLeft);
            if (!tLess(pLast[-1], *pRight) && !tLess(*pRight, pLast[-1]))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, pLast[-1]);
        Index* pBack = pLeft - 1;
        ++pLeft;
        for (Index* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Index* p = pLast - 2; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140B68970(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140B68D30(pFirst, pLast, tLess);
    else
        {
        if (pLast > pFirst)
            InsertionSort(pFirst, pLast, tLess);
    }
}
