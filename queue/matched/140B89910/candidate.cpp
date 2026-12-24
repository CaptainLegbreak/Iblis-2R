#include <cstring>

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

struct Manager;
Manager* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs the same function, seen through the types this unit names
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

inline unsigned long long Length_140B89910(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

inline const char* Localize_140B89910(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

struct Channel_140B89910
{
    int nType;                              // 0x00
    char* pName;                            // 0x08
    unsigned long long nNameLength;         // 0x10
};

// The channel's display name: the localized Trade, Game or Lobby name for types 3, 4 and 5, else its own name.
// 0x0000000140B89910
void sub_0000000140B89910(Channel_140B89910* pThis, void* pOut)
{
    sub_0000000140B8B7B0();
    const char* pText;
    unsigned long long nLength;
    if (pThis->nType == 3)
    {
        pText = Localize_140B89910({ "TradeChat", 9 });
        nLength = Length_140B89910(pText);
    }
    else if (pThis->nType == 4)
    {
        pText = Localize_140B89910({ "GameChat", 8 });
        nLength = Length_140B89910(pText);
    }
    else if (pThis->nType == 5)
    {
        pText = Localize_140B89910({ "LobbyButton", 11 });
        nLength = Length_140B89910(pText);
    }
    else
    {
        pText = pThis->pName;
        nLength = pThis->nNameLength;
    }
    ((String_1400357E0*)pOut)->assign(pText, nLength);
}
