#include <cstring>

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs the same function, seen through the types this unit names
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

inline unsigned long long Length_140C04390(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

inline const char* Localize_140C04390(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

struct Channel_140C04390
{
    int nType;                              // 0x00
    char* pName;                            // 0x08
    unsigned long long nNameLength;         // 0x10
};

// The channel's display name: the localized Trade, Game or Lobby name for types 3, 4 and 5, else its own name.
// 0x0000000140C04390
void sub_0000000140C04390(Channel_140C04390* pThis, void* pOut)
{
    sub_0000000140C062C0();
    const char* pText;
    unsigned long long nLength;
    if (pThis->nType == 3)
    {
        pText = Localize_140C04390({ "TradeChat", 9 });
        nLength = Length_140C04390(pText);
    }
    else if (pThis->nType == 4)
    {
        pText = Localize_140C04390({ "GameChat", 8 });
        nLength = Length_140C04390(pText);
    }
    else if (pThis->nType == 5)
    {
        pText = Localize_140C04390({ "LobbyButton", 11 });
        nLength = Length_140C04390(pText);
    }
    else
    {
        pText = pThis->pName;
        nLength = pThis->nNameLength;
    }
    ((String_140035890*)pOut)->assign(pText, nLength);
}
