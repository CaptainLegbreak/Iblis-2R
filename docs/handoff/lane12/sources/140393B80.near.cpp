// Applies a list of timed damage-over-time effects to a unit: each entry gets its own state, and what is left of
// the total goes to the state's skill or level when one is set.
// iblis: std:c++17
#include "D2Assert.h"
#include <optional>
#include <algorithm>

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0xCC];
    D2GameStrc* pGame;                      // 0xD8
};
void sub_0000000140393770(D2GameStrc* pGame, unsigned int nSourceUnitId, int nSourceType, D2UnitStrc* pUnit, int nAmount, int nLength, int nSkillId, int nSkillLevel, int nSourceId);   // 0x0000000140393770

struct Part_140393B80
{
    int nSourceId;                          // 0x00
    int nAmount;                            // 0x04
    int nLength;                            // 0x08

    Part_140393B80(const Part_140393B80& o) { nLength = o.nLength; nAmount = o.nAmount; nSourceId = o.nSourceId; }
};
struct Effect_140393B80
{
    char p00[8];
    std::optional<int> tSkillId;            // 0x08
    std::optional<int> tSkillLevel;         // 0x10
    char p18[0x20];
    int nAmount;                            // 0x38
    int nLength;                            // 0x3C
    Part_140393B80* pParts;                 // 0x40
    unsigned long long nParts;              // 0x48

    Part_140393B80* begin() const { return pParts; }
    Part_140393B80* end() const { return pParts + nParts; }
};

inline int UNITS_GetType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->dwUnitType;
}

static inline void Apply_140393B80(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nAmount, int nLength, int nSkillId, int nSkillLevel, int nSourceId)
{
    sub_0000000140393770(pSource->pGame, pSource->id, UNITS_GetType(pSource), pUnit, nAmount, nLength, nSkillId, nSkillLevel, nSourceId);
}

// 0x0000000140393B80
void sub_0000000140393B80(D2UnitStrc* pSource, D2UnitStrc* pUnit, const Effect_140393B80& tEffect)
{
    int nAmount = 0;
    int nLength = 0;
    for (const Part_140393B80 tPart : tEffect)
    {
        nAmount += tPart.nAmount;
        nLength += tPart.nLength;
        Apply_140393B80(pSource, pUnit, tPart.nAmount, tPart.nLength, -1, -1, tPart.nSourceId);
    }
    if (tEffect.tSkillId.has_value())
        Apply_140393B80(pSource, pUnit, tEffect.nAmount - nAmount, tEffect.nLength - nLength, *tEffect.tSkillId, -1, -1);
    else if (tEffect.tSkillLevel.has_value())
        Apply_140393B80(pSource, pUnit, tEffect.nAmount - nAmount, tEffect.nLength - nLength, -1, *tEffect.tSkillLevel, -1);
}
