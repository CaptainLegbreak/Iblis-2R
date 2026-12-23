
#include <cstring>

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014070C900(void* pString);   // 0x000000014070C900

// 0x000000014070C8B0
void sub_000000014070C8B0(void* pString, const char* szText)
{
    ((String_140035890*)pString)->assign(szText, *szText ? strlen(szText) : 0);
    sub_000000014070C900(pString);
}
