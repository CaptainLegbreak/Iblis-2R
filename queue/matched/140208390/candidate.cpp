#include <string.h>
struct D2UnitStrc;
struct Context_140208390;
struct Skill_140208390;

struct SkillRecord_140208390
{
    char pad0[0x24C];
    unsigned char nShift;               // 0x24C
    char pad24D[3];
    int nValue;                         // 0x250
};

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*, int, unsigned short); // 0x0000000140254600
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Writes the record's value (scaled by its shift, plus the unit's stat 0x89) as text.
// 0x0000000140208390
void sub_0000000140208390(Context_140208390* pContext, D2UnitStrc* pUnit, Skill_140208390* pSkill, SkillRecord_140208390* pRecord,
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
    sub_0000000140203970(szText, nValue, nValue + 1);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    ((String_140035890*)pString)->assign(szText, nLength);
}
