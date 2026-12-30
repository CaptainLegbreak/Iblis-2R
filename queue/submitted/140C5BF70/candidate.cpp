// iblis: std:c++17
#include <cstring>
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* StrGetStringByKey(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return StrGetStringByKey(&tKey); }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// A string made from a text.
struct NewString
{
    char aData[0x28];                       // 0x00

    __forceinline NewString(const char* szText) { sub_000000014005CDB0((String_1400357E0*)this, szText, *szText ? strlen(szText) : 0); }
    __forceinline NewString(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~NewString();
};
struct D2UnitStrc
{
    int nType;                              // 0x000
    char pad04[4];
    int nClass;                             // 0x008
    char pad0C[0x1BD - 0x0C];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1400670E0
{
    char pad00[0x36];
    unsigned short wNameStr;                // 0x36
};
// A monster class: the record its statistics are in, and more.
struct Class_141D22FEC
{
    short nMonStats;                        // 0x00
    char pad02[14];
};
extern Class_141D22FEC g_0000000141D22FEC[];   // 0x0000000141D22FEC
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern const char g_0000000141568C30[];   // 0x0000000141568C30
int sub_00000001401CFD50(D2UnitStrc* pPlayer, bool bLeft);   // 0x00000001401CFD50
// iblis: differs this unit declares it on its own view of the same types
int sub_0000000140C9CB30(int nAttackRating);   // 0x0000000140C9CB30
extern const unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
char* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
// iblis: differs the text a key stands for
int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
// Where the class of a player's unit stands in the list of the player classes; -1 when it isn't there.
__forceinline unsigned int GetClassIndex(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    if (pUnit->nType != 0)
        return -1;
    for (unsigned int i = 0; i < 8; ++i)
    {
        if (g_0000000141C79000[i] == pUnit->nClass)
            return i;
    }
    return -1;
}
__forceinline short GetClass(unsigned int nMonster) { return g_0000000141D22FEC[nMonster].nMonStats; }
__forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
__forceinline const int& Clamp(const int& nValue, const int& nLow, const int& nHigh) { return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue; }
// A name without the "[x]" in front that says which form the words around it take.
__forceinline const char* SkipForm(const char* szName)
{
    unsigned long long n = strlen(szName);
    bool bFound = false;
    for (; n; --n)
    {
        if (szName[n] == ']')
        {
            bFound = true;
            break;
        }
    }
    if (!bFound)
        bFound = szName[n] == ']';
    if (bFound && n >= 3 && szName[n - 3] == '[')
        szName += n + 1;
    return szName;
}
struct CharacterStatsPanel
{
    NewString GetChanceToHitText(D2UnitStrc* pPlayer, bool bLeft);
};

// The chance to hit the monster that was hit last, as the tooltip says it; empty when there is none.
// 0x0000000140C5BF70
NewString CharacterStatsPanel::GetChanceToHitText(D2UnitStrc* pPlayer, bool bLeft)
{
    int nChance = 0;
    nChance = sub_0000000140C9CB30(sub_00000001401CFD50(pPlayer, bLeft));
    if (nChance == 0)
        return NewString(g_0000000141568C30, 0);
    const unsigned char nVersion = UNITS_GetVersion(pPlayer);
    nChance = Clamp(nChance, 5, 95);
    const unsigned int nIndex = GetClassIndex(pPlayer);
    const short nClass = GetClass(nIndex);
    Record_1400670E0* const monsterStats = sub_00000001400670E0(nVersion, nClass);
    char szText[0x100] = {};
    char szLine[0x100];
    const char* const szName = SkipForm(sub_0000000140477C70(monsterStats->wNameStr, g_00000001419018F8));
    sub_000000014016A0F0(szLine, Localize({ "charmonsterX", 12 }), szName, nChance);
    sub_0000000140B4BB80(szText, sizeof(szText), szLine);
    sub_0000000140B4BB80(szText, sizeof(szText), Localize({ "newline", 7 }));
    sub_0000000140B4BB80(szText, sizeof(szText), Localize({ "charavghit", 10 }));
    return NewString(szText);
}
