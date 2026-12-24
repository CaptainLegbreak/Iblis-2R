// iblis: std:c++17
#include <cstring>
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_00000001404C3C50(&tKey); }
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// A string made from a text.
struct NewString
{
    char aData[0x28];                       // 0x00

    __forceinline NewString(const char* szText) { sub_000000014005CDA0((String_140035890*)this, szText, *szText ? strlen(szText) : 0); }
    __forceinline NewString(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~NewString();
};
struct D2UnitStrc
{
    char pad00[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14006CAE0
{
    char pad00[0x36];
    unsigned short wNameStr;                // 0x36
};
// A monster class: the record its statistics are in, and more.
struct Class_141E1222C
{
    short nMonStats;                        // 0x00
    char pad02[14];
};
extern Class_141E1222C g_0000000141E1222C[];   // 0x0000000141E1222C
extern void* g_00000001419F0968;   // 0x00000001419F0968
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
int sub_0000000140212DC0(D2UnitStrc* pPlayer, bool bLeft);   // 0x0000000140212DC0
int sub_0000000140D1F740(int nAttackRating);   // 0x0000000140D1F740
int sub_00000001400744E0(void* pHandle);   // 0x00000001400744E0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
char* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
// iblis: differs the text a key stands for
int sub_00000001401A79E0(char* szBuffer, const char* szFormat, ...);   // 0x00000001401A79E0
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
__forceinline short GetClass(unsigned int nMonster) { return g_0000000141E1222C[nMonster].nMonStats; }
__forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
__forceinline const int& Clamp(const int& nValue, const int& nLow, const int& nHigh) { return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue; }
// A name without the "[x]" in front that says which form the words around it take.
__forceinline const char* SkipForm(const char* szName)
{
    unsigned long long n = strlen(szName);
    while (n && szName[n] != ']')
        --n;
    if (szName[n] == ']' && n >= 3 && szName[n - 3] == '[')
        szName += n + 1;
    return szName;
}
struct CharacterStatsPanel
{
    NewString GetChanceToHitText(D2UnitStrc* pPlayer, bool bLeft);
};

// The chance to hit the monster that was hit last, as the tooltip says it; empty when there is none.
// 0x0000000140CDA5E0
NewString CharacterStatsPanel::GetChanceToHitText(D2UnitStrc* pPlayer, bool bLeft)
{
    int nChance = 0;
    nChance = sub_0000000140D1F740(sub_0000000140212DC0(pPlayer, bLeft));
    if (nChance == 0)
        return NewString(g_00000001415F6C40, 0);
    const unsigned char nVersion = UNITS_GetVersion(pPlayer);
    nChance = Clamp(nChance, 5, 95);
    const short nClass = GetClass(sub_00000001400744E0(pPlayer));
    Record_14006CAE0* const monsterStats = sub_000000014006CAE0(nVersion, nClass);
    char szText[0x100] = {};
    char szLine[0x100];
    const char* const szName = SkipForm(sub_00000001404C3B50(monsterStats->wNameStr, g_00000001419F0968));
    sub_00000001401A79E0(szLine, Localize({ "charmonsterX", 12 }), szName, nChance);
    sub_0000000140BC5F20(szText, sizeof(szText), szLine);
    sub_0000000140BC5F20(szText, sizeof(szText), Localize({ "newline", 7 }));
    sub_0000000140BC5F20(szText, sizeof(szText), Localize({ "charavghit", 10 }));
    return NewString(szText);
}
