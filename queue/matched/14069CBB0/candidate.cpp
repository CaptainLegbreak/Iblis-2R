
#include <cstring>

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014069CC00(void* pString);   // 0x000000014069CC00

// 0x000000014069CBB0
void sub_000000014069CBB0(void* pString, const char* szText)
{
    ((String_1400357E0*)pString)->assign(szText, *szText ? strlen(szText) : 0);
    sub_000000014069CC00(pString);
}
