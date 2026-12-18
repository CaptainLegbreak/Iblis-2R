// 0x00000001405D1AD0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). The median-of-three step of bc::sort over pet candidates, ordered by the int at +0x10 from
// high to low; bc's checked comparison asserts the order is strict (sort.h line 67, a message assert) whenever a
// comparison holds. The comparator takes the 0x28-byte elements by value and the checked comparison takes the
// comparator by value: that keeps the asserts alive (MSVC cannot fold them), gives the rbp frame of 0x50 (two element
// copies) and puts the closure in r9's home.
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

struct D2AiPetCandidateStrc
{
    D2UnitStrc* pTarget;                               // +0x00
    void* p08;                                         // +0x08
    int nScore;                                        // +0x10
    int nSkillId;                                      // +0x14
    int nSkillLevel;                                   // +0x18
    int n1C;                                           // +0x1C
    int n20;                                           // +0x20
    unsigned char nTargetMode;                         // +0x24
    unsigned char bFixed;                              // +0x25
};

struct CandidateGreater
{
    bool operator()(D2AiPetCandidateStrc tLeft, D2AiPetCandidateStrc tRight) const
    {
        return tLeft.nScore > tRight.nScore;
    }
};

template<class Compare>
__forceinline bool CheckedCompare(Compare tCompare, const D2AiPetCandidateStrc& tLeft, const D2AiPetCandidateStrc& tRight)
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

// 0x00000001405D1AD0
D2AiPetCandidateStrc* sub_00000001405D1AD0(D2AiPetCandidateStrc* pFirst, D2AiPetCandidateStrc* pMiddle, D2AiPetCandidateStrc* pLast, CandidateGreater tCompare)
{
    if (CheckedCompare(tCompare, *pFirst, *pMiddle))
    {
        if (CheckedCompare(tCompare, *pMiddle, *pLast))
            return pMiddle;
        if (CheckedCompare(tCompare, *pFirst, *pLast))
            return pLast;
        return pFirst;
    }

    if (CheckedCompare(tCompare, *pFirst, *pLast))
        return pFirst;
    if (CheckedCompare(tCompare, *pMiddle, *pLast))
        return pLast;
    return pMiddle;
}
