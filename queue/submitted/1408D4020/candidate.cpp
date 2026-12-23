#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Shared_140144890
{
    unsigned int nKey;                      // 0x0000
    char unk0x0004[0x4684];
    std::atomic<long> nRefCount;            // 0x4688
};
void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;   // 0x0000000141E4EC48

inline void Release(Shared_140144890* pObject)
{
    if (pObject && pObject->nRefCount.fetch_sub(1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}
// A counted reference; the sort only moves it.
struct Reference
{
    Shared_140144890* pObject;              // 0x00

    Reference(Reference&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    Reference& operator=(Reference&& tOther)
    {
        Release(pObject);
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
};
inline void Swap(Reference& tLeft, Reference& tRight)
{
    Shared_140144890* const p = tRight.pObject;
    tRight.pObject = tLeft.pObject;
    tLeft.pObject = p;
}
struct Less
{
    bool operator()(const Reference& tLeft, const Reference& tRight) const { return tLeft.pObject->nKey < tRight.pObject->nKey; }
};
Reference* sub_00000001408D4530(Reference* pFirst, Reference* pLast, Less tLess);   // 0x00000001408D4530
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_00000001408D4690(Reference* pFirst, Reference* pLast, Less tLess);   // 0x00000001408D4690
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


// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x00000001408D4020
void sub_00000001408D4020(Reference* pFirst, Reference* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Reference* const pPivot = pLast - 1;
        Reference* pLeft = pFirst;
        Reference* pRight = pPivot;
        Reference* pLeftEqual = pFirst;
        Reference* pRightEqual = pPivot;
        Swap(*sub_00000001408D4530(pFirst, pLast, tLess), *pPivot);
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
        Reference* pBack = pLeft - 1;
        ++pLeft;
        for (Reference* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Reference* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408D4020(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001408D4690(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
