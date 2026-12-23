struct Key_0000000140B713A0;
bool sub_0000000140B713A0(const Key_0000000140B713A0* pLeft, const Key_0000000140B713A0* pRight);   // 0x0000000140B713A0
typedef Key_0000000140B713A0* Entry_140B72040;
struct Less
{
    // The function to compare with. It is always the one below: link-time code generation calls that one directly.
    bool (*pfnLess)(const Key_0000000140B713A0* pLeft, const Key_0000000140B713A0* pRight);   // 0x00

    bool operator()(const Entry_140B72040& pLeft, const Entry_140B72040& pRight) const { return sub_0000000140B713A0(pLeft, pRight); }
};
Entry_140B72040* sub_0000000140B72200(Entry_140B72040* p1, Entry_140B72040* p2, Entry_140B72040* p3);   // 0x0000000140B72200
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline Entry_140B72040* Median3(Entry_140B72040* p1, Entry_140B72040* p2, Entry_140B72040* p3, Less tLess) { return sub_0000000140B72200(p1, p2, p3); }
void sub_0000000140B72040(Entry_140B72040* pFirst, Entry_140B72040* pLast);   // 0x0000000140B72040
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
// 0x0000000140B71D10
void sub_0000000140B71D10(Entry_140B72040* pFirst, Entry_140B72040* pLast, long long nDepth, Less tLess)
{
    // Not original: a copy whose member is read and dropped. The game's build stores the function's address in its stack slot and
    // never reads it, because link-time code generation put the one function there is in place of every use.
    Less tKeep = tLess;
    Less* const pKeep = &tKeep;
    (void)pKeep->pfnLess;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_140B72040* const pPivot = pLast - 1;
        Entry_140B72040* pLeft = pFirst;
        Entry_140B72040* pRight = pPivot;
        Entry_140B72040* pLeftEqual = pFirst;
        Entry_140B72040* pRightEqual = pPivot;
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
        Entry_140B72040* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_140B72040* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_140B72040* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140B71D10(pFirst, pBack + 1, nDepth, { sub_0000000140B713A0 });
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140B72040(pFirst, pLast);
    else
        InsertionSort(pFirst, pLast, tLess);
}
