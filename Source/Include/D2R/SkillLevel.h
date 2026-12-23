// The cap on a skill's level: between 0 and the highest level in the experience table (data tables +0x1500, first row,
// first class). The game's code is plainly Min(Max(nLevel, 0), nMaxLevel). The retail build's profile said that the cap is
// never reached, so it kept a jump and read the limit a second time:
//     cmp r, [max]; jl done; mov r, [max]
// where a unit compiled on its own gets a cmov.
//
// non-original: the second read is volatile, which keeps that jump. No ordinary source does (docs/MATCHING_LESSONS.md, "The
// skill level cap"). Allowed by the owner on 2026-12-22 for this one check only: include this header where the original
// has these three instructions on the limit at +0x1500, and nowhere else. Any other hand-written volatile stays refused.
#pragma once
#include <cstddef>

// T is the unit's own view of the data tables: a struct with pExperienceTxt at 0x1500, whose first int is the limit.
template <class T>
__forceinline int SKILLS_CapSkillLevel(int nLevel, const T* pDataTables)
{
    static_assert(offsetof(T, pExperienceTxt) == 0x1500, "only for the experience table's level limit");
    const int* pMaxLevel = reinterpret_cast<const int*>(pDataTables->pExperienceTxt);
    int nResult = nLevel > 0 ? nLevel : 0;
    if (nResult >= *pMaxLevel)
    {
        nResult = *static_cast<const volatile int*>(pMaxLevel);
    }
    return nResult;
}
