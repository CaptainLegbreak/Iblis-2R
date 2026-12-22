#include <cstring>
struct Unit;
struct Table_140209430;
void* sub_00000001402069A0(Unit* pUnit);   // 0x00000001402069A0
bool sub_0000000140206B50(Unit* pUnit);   // 0x0000000140206B50
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890;
struct Param2_140069E00
{
    unsigned long long n;
    Param2_140069E00(unsigned long long nValue) : n(nValue) {}
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
struct Weapon_140209430;
void sub_0000000140208460(unsigned char nVersion, Unit* pUnit, int* pMin, int* pMax, int* pColor, int nUnk6, int nUnk7, void* pSkill, int nUnk9, void* pWeapon);   // 0x0000000140208460
// iblis: differs with the arguments that this caller sets up


// Writes the damage range of a skill used with the unit's weapon into the text, and says which color it takes.
// 0x0000000140209430
void sub_0000000140209430(unsigned char nVersion, Unit* pUnit, void* pSkill, void* pRecord, void* pUnused5, void* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pRecord)
        return;
    int nMin = 0;
    int nMax = 0;
    *pColor = 0;
    void* pWeapon = sub_00000001402069A0(pUnit);
    if (!pWeapon)
        return;
    sub_0000000140208460(nVersion, pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0, pWeapon);
    sub_0000000140206B50(pUnit);
    char szRange[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_0000000140203970(szRange, nMin, nTop);
    sub_0000000140069E00((String_140035890*)pText, szRange, szRange[0] ? strlen(szRange) : 0);
}
