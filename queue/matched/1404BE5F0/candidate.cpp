struct D2UnitStrc;
struct AiPetAction
{
    D2UnitStrc* pTarget;                    // 0x00
    void* p08;                              // 0x08
    int nWeight;                            // 0x10
    int nCost;                              // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    unsigned char nTargetMode;              // 0x24
    unsigned char bFixed;                   // 0x25
};
struct Less
{
    bool operator()(AiPetAction tLeft, AiPetAction tRight) const { return tLeft.nWeight > tRight.nWeight; }
};
AiPetAction* sub_00000001404BEAC0(AiPetAction* pFirst, AiPetAction* pLast, Less tLess);   // 0x00000001404BEAC0
void sub_00000001404BEC40(AiPetAction* pFirst, long long nHole, long long nCount, AiPetAction& tValue, Less tLess);   // 0x00000001404BEC40
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline void AdjustHeap(AiPetAction* pFirst, long long nHole, long long nCount, AiPetAction& tValue, Less tLess) { sub_00000001404BEC40(pFirst, nHole, nCount, tValue, tLess); }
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
// 0x00000001404BE5F0
void sub_00000001404BE5F0(AiPetAction* pFirst, AiPetAction* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        // non-original: held in a one-member struct, which gives the original's register choice
        struct Holder { AiPetAction* p; };
        Holder tPivot;
        tPivot.p = pLast - 1;
        AiPetAction*& pPivot = tPivot.p;
        AiPetAction* pLeft = pFirst;
        AiPetAction* pRight = pPivot;
        AiPetAction* pLeftEqual = pFirst;
        AiPetAction* pRightEqual = pPivot;
        Swap(*sub_00000001404BEAC0(pFirst, pLast, tLess), *pPivot);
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
        AiPetAction* pBack = pLeft - 1;
        ++pLeft;
        for (AiPetAction* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (AiPetAction* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001404BE5F0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
