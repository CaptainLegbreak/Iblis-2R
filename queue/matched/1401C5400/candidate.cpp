#include <string.h>
struct D2UnitStrc;
struct Context_1401C5400;
struct Skill_1401C5400;

struct SkillRecord_1401C5400
{
    char pad0[0x24C];
    unsigned char nShift;               // 0x24C
    char pad24D[3];
    int nValue;                         // 0x250
};

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*, int, unsigned short); // 0x000000014020E7C0
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Writes the record's value (scaled by its shift, plus the unit's stat 0x89) as text.
// 0x00000001401C5400
void sub_00000001401C5400(Context_1401C5400* pContext, D2UnitStrc* pUnit, Skill_1401C5400* pSkill, SkillRecord_1401C5400* pRecord,
                          int nLevel, void* pString, int nIndex, int* pResult)
{
    if (!pSkill)
        return;
    if (!pRecord)
        return;
    int nValue = pRecord->nValue << (pRecord->nShift - 8);
    *pResult = 0;
    nValue += STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x89, 0);
    char szText[32];
    sub_00000001401C0B90(szText, nValue, nValue + 1);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    ((String_1400357E0*)pString)->assign(szText, nLength);
}
