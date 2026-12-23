struct Value
{
    long long nValue;
};
bool sub_00000001407814B0(const long long& nLeft, const long long& nRight);   // 0x00000001407814B0
struct Less
{
    // The function to compare with. It is always the one below: link-time code generation calls that one directly.
    bool (*pfnLess)(const long long& nLeft, const long long& nRight);   // 0x00

    bool operator()(const Value& tLeft, const Value& tRight) const { return sub_00000001407814B0(tLeft.nValue, tRight.nValue); }
};
const long long& sub_00000001407823E0(const long long& n1, const long long& n2, const long long& n3);   // 0x00000001407823E0
inline Value* Median3(Value* p1, Value* p2, Value* p3, Less tLess) { return reinterpret_cast<Value*>(const_cast<long long*>(&sub_00000001407823E0(p1->nValue, p2->nValue, p3->nValue))); }
void sub_0000000140782200(Value* pFirst, Value* pLast);   // 0x0000000140782200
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
// 0x0000000140781EB0
void sub_0000000140781EB0(Value* pFirst, Value* pLast, long long nDepth, Less tLess)
{
    // Not original: a copy whose member is read and dropped. The game's build stores the function's address in its stack slot and
    // never reads it, because link-time code generation put the one function there is in place of every use.
    Less tKeep = tLess;
    Less* const pKeep = &tKeep;
    (void)pKeep->pfnLess;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Value* const pPivot = pLast - 1;
        Value* pLeft = pFirst;
        Value* pRight = pPivot;
        Value* pLeftEqual = pFirst;
        Value* pRightEqual = pPivot;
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
        Value* pBack = pLeft - 1;
        ++pLeft;
        for (Value* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Value* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140781EB0(pFirst, pBack + 1, nDepth, { sub_00000001407814B0 });
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140782200(pFirst, pLast);
    else
        InsertionSort(pFirst, pLast, tLess);
}
