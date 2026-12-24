#include <cstring>
struct Unit;
struct Table_1401C64A0;
void* sub_00000001401C3BC0(Unit* pUnit);   // 0x00000001401C3BC0
bool sub_00000001401C3D70(Unit* pUnit);   // 0x00000001401C3D70
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0;
struct Param2_1400648B0
{
    unsigned long long n;
    Param2_1400648B0(unsigned long long nValue) : n(nValue) {}
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Weapon_1401C64A0;
void sub_00000001401C54D0(unsigned char nVersion, Unit* pUnit, int* pMin, int* pMax, int* pColor, int nUnk6, int nUnk7, void* pSkill, int nUnk9, void* pWeapon);   // 0x00000001401C54D0
// iblis: differs with the arguments that this caller sets up


// Writes the damage range of a skill used with the unit's weapon into the text, and says which color it takes.
// 0x00000001401C64A0
void sub_00000001401C64A0(unsigned char nVersion, Unit* pUnit, void* pSkill, void* pRecord, void* pUnused5, void* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pRecord)
        return;
    int nMin = 0;
    int nMax = 0;
    *pColor = 0;
    void* pWeapon = sub_00000001401C3BC0(pUnit);
    if (!pWeapon)
        return;
    sub_00000001401C54D0(nVersion, pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0, pWeapon);
    sub_00000001401C3D70(pUnit);
    char szRange[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_00000001401C0B90(szRange, nMin, nTop);
    ((String_1400357E0*)pText)->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}
