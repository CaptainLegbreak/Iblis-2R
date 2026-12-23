// Assigns a C string to the string member at +0x20; an empty string is assigned with length 0.
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// 0x0000000141358D80
void sub_0000000141358D80(char* pThis, const char* pText)
{
    if (*pText)
        sub_0000000140069E00(pThis + 0x20, pText, strlen(pText));
    else
        sub_0000000140069E00(pThis + 0x20, pText, 0);
}
