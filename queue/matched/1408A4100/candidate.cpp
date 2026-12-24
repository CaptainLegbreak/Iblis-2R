// iblis: std:c++17
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

class RefCount_1400869B0
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    SharedPtr_1400869B0(SharedPtr_1400869B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_1400869B0()
    {
        if (pRep)
            pRep->DecrementUses();
    }
};
// The verified tree names the shared pointer's move assignment as this pair's move constructor (same code).
struct OwnedPair_14050F400
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F400(OwnedPair_14050F400&& tOther);   // 0x00000001400869B0
};

struct Entry_1408A4C10
{
    unsigned int nKey;                      // 0x00
    SharedPtr_1400869B0 tObject;            // 0x08
    float fValue;                           // 0x18
    Inner_1404B0A80 tName;                  // 0x20

    Entry_1408A4C10(Entry_1408A4C10&& tOther)
        : nKey(tOther.nKey), tObject(static_cast<SharedPtr_1400869B0&&>(tOther.tObject)), fValue(tOther.fValue),
          tName(static_cast<Inner_1404B0A80&&>(tOther.tName))
    {
    }
    Entry_1408A4C10& operator=(Entry_1408A4C10&& tOther)
    {
        nKey = tOther.nKey;
        new (&tObject) OwnedPair_14050F400(static_cast<OwnedPair_14050F400&&>(*(OwnedPair_14050F400*)&tOther.tObject));
        fValue = tOther.fValue;
        ((String_14007A040*)&tName)->MoveFrom(*(String_14007A040*)&tOther.tName);
        return *this;
    }
};
struct Entry_1408A46D0;
void sub_00000001408A46D0(Entry_1408A46D0* pA, Entry_1408A46D0* pB);   // 0x00000001408A46D0
inline void Swap(Entry_1408A4C10& tLeft, Entry_1408A4C10& tRight) { sub_00000001408A46D0(reinterpret_cast<Entry_1408A46D0*>(&tLeft), reinterpret_cast<Entry_1408A46D0*>(&tRight)); }
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
    bool operator()(const Entry_1408A4C10& tLeft, const Entry_1408A4C10& tRight) const { return tLeft.nKey < tRight.nKey; }
};
Entry_1408A4C10* sub_00000001408A4560(Entry_1408A4C10* pFirst, Entry_1408A4C10* pLast, Less tLess);   // 0x00000001408A4560
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_00000001408A4900(Entry_1408A4C10* pFirst, Entry_1408A4C10* pLast, Less tLess);   // 0x00000001408A4900
void sub_00000001408A4C10(Entry_1408A4C10* pFirst, long long nHole, long long nCount, Entry_1408A4C10&& tValue, Less tLess);   // 0x00000001408A4C10
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline void AdjustHeap(Entry_1408A4C10* pFirst, long long nHole, long long nCount, Entry_1408A4C10& tValue, Less tLess) { sub_00000001408A4C10(pFirst, nHole, nCount, static_cast<Entry_1408A4C10&&>(tValue), tLess); }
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

template<class T, class L> inline void HeapSort(T* pFirst, T* pLast, L tLess)
{
    sub_00000001408A4900(pFirst, pLast, tLess);
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        AdjustHeap(pFirst, 0, pLast - pFirst, tValue, tLess);
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x00000001408A4100
void sub_00000001408A4100(Entry_1408A4C10* pFirst, Entry_1408A4C10* pSlot, long long nDepth, Less tLess)
{
    // non-original: the end parameter is used again, by reference, as the left position, which gives the original's stack slots.
    Entry_1408A4C10* const pLast = pSlot;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_1408A4C10* const pPivot = pLast - 1;
        Entry_1408A4C10*& pLeft = pSlot;
        pLeft = pFirst;
        Entry_1408A4C10* pRight = pPivot;
        Entry_1408A4C10* pLeftEqual = pFirst;
        Entry_1408A4C10* pRightEqual = pPivot;
        Swap(*sub_00000001408A4560(pFirst, pLast, tLess), *pPivot);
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
        Entry_1408A4C10* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_1408A4C10* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_1408A4C10* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408A4100(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
