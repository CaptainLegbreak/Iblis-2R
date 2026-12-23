typedef const char* Text;
inline int Compare(const char* szLeft, const char* szRight)
{
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder { int nValue; };
    Holder tLeft;
    tLeft.nValue = static_cast<unsigned char>(*szLeft++);
    int nLeft = tLeft.nValue;
    Holder tRight;
    tRight.nValue = static_cast<unsigned char>(*szRight++);
    int nRight = tRight.nValue;
    while (nLeft && nLeft == nRight)
    {
        nLeft = static_cast<unsigned char>(*szLeft++);
        nRight = static_cast<unsigned char>(*szRight++);
    }
    return nLeft - nRight;
}
struct Less
{
    bool operator()(const Text& szLeft, const Text& szRight) const { return Compare(szLeft, szRight) < 0; }
};
Text* sub_0000000140854CE0(Text* p1, Text* p2, Text* p3);   // 0x0000000140854CE0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline Text* Median3(Text* p1, Text* p2, Text* p3, Less tLess) { return sub_0000000140854CE0(p1, p2, p3); }
void sub_0000000140854E00(Text* pFirst, long long nHole, long long nCount, Text& tValue, Less tLess);   // 0x0000000140854E00
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline void AdjustHeap(Text* pFirst, long long nHole, long long nCount, Text& tValue, Less tLess) { sub_0000000140854E00(pFirst, nHole, nCount, tValue, tLess); }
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
template<class T, class L> inline void HeapSort(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            T tValue(pFirst[nHole]);
            AdjustHeap(pFirst, nHole, nCount, tValue, tLess);
            if (nHole == 0)
                break;
        }
    }
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(*pLast);
        *pLast = *pFirst;
        AdjustHeap(pFirst, 0, pLast - pFirst, tValue, tLess);
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140853DB0
void sub_0000000140853DB0(Text* pFirst, Text* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Text* const pPivot = pLast - 1;
        Text* pLeft = pFirst;
        Text* pRight = pPivot;
        Text* pLeftEqual = pFirst;
        Text* pRightEqual = pPivot;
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
        Text* pBack = pLeft - 1;
        ++pLeft;
        for (Text* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Text* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140853DB0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
