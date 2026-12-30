#include <string.h>

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    StringView_0000000140077380() {}
    StringView_0000000140077380(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// A chat's kind and the name it goes by.
struct Kind_140B96F80
{
    int nKind;                              // 0x00
    String_1400357E0 tName;                 // 0x08

    Kind_140B96F80& operator=(const Kind_140B96F80& t)
    {
        nKind = t.nKind;
        tName.assign(t.tName.pData, t.tName.nSize);
        return *this;
    }
};
extern Kind_140B96F80 g_0000000141C2EAD0;   // 0x0000000141C2EAD0
extern Kind_140B96F80 g_0000000141C2EA40;   // 0x0000000141C2EA40
extern Kind_140B96F80 g_0000000141C2EB30;   // 0x0000000141C2EB30

__forceinline unsigned long long Length(const char* szText) { return *szText ? strlen(szText) : 0; }
__forceinline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long n = nLeft;
    if (nRight < nLeft)
        n = nRight;
    const int nResult = n ? memcmp(pLeft, pRight, n) : 0;
    return nResult ? nResult : static_cast<int>(nLeft - nRight);
}
__forceinline bool Is(const StringView_0000000140077380& tName, const char* pText, unsigned long long nSize)
{
    return Compare(tName.pData, tName.nSize, pText, nSize) == 0;
}
__forceinline bool Is(const StringView_0000000140077380& tName, const char* szText)
{
    return Compare(tName.pData, tName.nSize, szText, Length(szText)) == 0;
}

struct Chats_140B96F80
{
    bool sub_0000000140B96F80(const StringView_0000000140077380& tName, Kind_140B96F80* pKind);
};

// Finds the kind of chat that a tab's name stands for, whether the name is the plain one or the one in the player's language.
// 0x0000000140B96F80
bool Chats_140B96F80::sub_0000000140B96F80(const StringView_0000000140077380& tName, Kind_140B96F80* pKind)
{
    bool bFound = false;
    if (Is(tName, "Lobby", 5) || Is(tName, StrGetStringByKey(StringView_0000000140077380("LobbyButton", 11))))
    {
        bFound = true;
        *pKind = g_0000000141C2EAD0;
    }
    else if (Is(tName, "Game Chat", 9) || Is(tName, StrGetStringByKey(StringView_0000000140077380("GameChat", 8))))
    {
        bFound = true;
        *pKind = g_0000000141C2EA40;
    }
    else if (Is(tName, "Trade", 5) || Is(tName, StrGetStringByKey(StringView_0000000140077380("TradeChat", 9))))
    {
        bFound = true;
        *pKind = g_0000000141C2EB30;
    }
    return bFound;
}
