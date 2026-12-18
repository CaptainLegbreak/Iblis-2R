// 0x00000001405D15E0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). bc::sort's introsort loop over the pet AI's 0x28-byte actions, greater weight (+0x10) first:
// while more than 32 elements are left and the depth allowance lasts, a ninther median (four calls to 0x1405D1AD0)
// is swapped to the end and a three-way partition (Bentley-McIlroy, equal elements gathered at both ends and then
// swapped to the middle) splits the range; the left part recurses, the loop goes on with the right. Too deep: heap
// sort (0x1405D1CA0); small: insertion sort. Every comparison is bc's checked one (sort.h line 67), with the
// comparator taking the actions by value as in 0x1405D1AD0 and 0x1405D1B90.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs bc's BC_ASSERT records carry a fifth field, the "BC_ASSERT: ..." details

struct D2UnitStrc;

struct AiPetAction
{
    D2UnitStrc* pTarget;                               // +0x00
    void* p08;                                         // +0x08
    int nWeight;                                       // +0x10
    int nCost;                                         // +0x14
    int n18;                                           // +0x18
    int n1C;                                           // +0x1C
    int n20;                                           // +0x20
    unsigned char nTargetMode;                         // +0x24
    unsigned char bFixed;                              // +0x25
};

struct CompareActions
{
    bool operator()(AiPetAction tLeft, AiPetAction tRight) const
    {
        return tLeft.nWeight > tRight.nWeight;
    }
};

AiPetAction* sub_00000001405D1AD0(AiPetAction* pFirst, AiPetAction* pMiddle, AiPetAction* pLast, CompareActions tCompare);   // 0x00000001405D1AD0
void sub_00000001405D1CA0(AiPetAction* pFirst, AiPetAction* pLast, CompareActions tCompare);   // 0x00000001405D1CA0

template<class Compare>
__forceinline bool CheckedCompare(Compare tCompare, const AiPetAction& tLeft, const AiPetAction& tRight)
{
    if (tCompare(tLeft, tRight))
    {
        if (tCompare(tRight, tLeft))
        {
            if ([](...) -> bool
                {
#line 67 "package_cache\\bc\\0.13.9\\include\\bc\\sort.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Not a valid strict weak ordering\"", "Assertion Failed", "BC_ASSERT: !comp(y, x)" };
                    return D2_ReportAssertMessage(&site, "Not a valid strict weak ordering");
                }())
                __debugbreak();
        }
        return true;
    }
    return false;
}

static __forceinline void SwapActions(AiPetAction& tLeft, AiPetAction& tRight)
{
    AiPetAction tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

struct AiPetActionRange
{
    AiPetAction* pFirst;
    AiPetAction* pLast;
};

template<class Compare>
__forceinline AiPetActionRange PartitionByMedianGuess(AiPetAction* pFirst, AiPetAction* pLast, Compare tCompare)
{
    AiPetAction* const pBack = pLast - 1;
    AiPetAction* i = pFirst;
    AiPetAction* j = pBack;
    AiPetAction* p = pFirst;
    AiPetAction* q = pBack;
    AiPetAction* const pMid = pFirst + (pLast - pFirst) / 2;
    const long long nStep = ((pBack - pFirst) + 1) / 8;
    AiPetAction* const pMedian1 = sub_00000001405D1AD0(pFirst, pFirst + nStep, pFirst + 2 * nStep, tCompare);
    AiPetAction* const pMedian2 = sub_00000001405D1AD0(pMid - nStep, pMid, pMid + nStep, tCompare);
    AiPetAction* const pMedian3 = sub_00000001405D1AD0(pBack - 2 * nStep, pBack - nStep, pBack, tCompare);
    SwapActions(*sub_00000001405D1AD0(pMedian1, pMedian2, pMedian3, tCompare), *pBack);

    for (;;)
    {
        while (CheckedCompare(tCompare, *i, *pBack))
            ++i;
        while (CheckedCompare(tCompare, *pBack, *--j))
        {
            if (j == pFirst)
                break;
        }
        if (i >= j)
            break;

        SwapActions(*i, *j);
        if (!CheckedCompare(tCompare, *i, *pBack) && !CheckedCompare(tCompare, *pBack, *i))
        {
            // the post-increment is stored before the swap: a named copy of the old position
            AiPetAction* const pEqual = p++;
            SwapActions(*pEqual, *i);
        }
        if (!CheckedCompare(tCompare, *pBack, *j) && !CheckedCompare(tCompare, *j, *pBack))
            SwapActions(*j, *--q);
        ++i;
    }

    SwapActions(*i, *pBack);
    j = i - 1;
    ++i;
    for (AiPetAction* k = pFirst; k + 1 < p; ++k, --j)
        SwapActions(*k, *j);
    for (AiPetAction* k = pBack - 1; k > q; --k, ++i)
        SwapActions(*i, *k);

    return { j + 1, i };
}

// 0x00000001405D15E0
void sub_00000001405D15E0(AiPetAction* pFirst, AiPetAction* pLast, long long nIdeal, CompareActions tCompare)
{
    while (pLast - pFirst > 32 && nIdeal > 0)
    {
        const AiPetActionRange tMid = PartitionByMedianGuess(pFirst, pLast, tCompare);
        nIdeal >>= 1;
        sub_00000001405D15E0(pFirst, tMid.pFirst, nIdeal, tCompare);
        pFirst = tMid.pLast;
    }

    if (pLast - pFirst > 32)
    {
        sub_00000001405D1CA0(pFirst, pLast, tCompare);
        return;
    }

    if (pLast > pFirst)
    {
        for (AiPetAction* i = pFirst + 1; i != pLast; ++i)
        {
            AiPetAction tValue = *i;
            AiPetAction* j = i;
            for (; j != pFirst && CheckedCompare(tCompare, tValue, *(j - 1)); --j)
                *j = *(j - 1);
            *j = tValue;
        }
    }
}
