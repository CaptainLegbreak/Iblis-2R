typedef int Element_140177960;
struct Less
{
    bool operator()(const Element_140177960& tLeft, const Element_140177960& tRight) const { return tLeft < tRight; }
};
Element_140177960* sub_0000000140177960(Element_140177960* pFirst, Element_140177960* pLast, Less tLess);   // 0x0000000140177960
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_0000000140177AA0(Element_140177960* pFirst, Element_140177960* pLast, Less tLess);   // 0x0000000140177AA0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read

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
    if (pLast > pFirst)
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

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140177240
void sub_0000000140177240(Element_140177960* pFirst, Element_140177960* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Element_140177960* const pPivot = pLast - 1;
        Element_140177960* pLeft = pFirst;
        Element_140177960* pRight = pPivot;
        Element_140177960* pLeftEqual = pFirst;
        Element_140177960* pRightEqual = pPivot;
        Swap(*sub_0000000140177960(pFirst, pLast, tLess), *pPivot);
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
        Element_140177960* pBack = pLeft - 1;
        ++pLeft;
        for (Element_140177960* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Element_140177960* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140177240(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140177AA0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
