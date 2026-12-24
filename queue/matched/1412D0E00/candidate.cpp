// Assigns a C string to the string member at +0x20; an empty string is assigned with length 0.
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x00000001412D0E00
void sub_00000001412D0E00(char* pThis, const char* pText)
{
    if (*pText)
        ((String_1400357E0*)(pThis + 0x20))->assign(pText, strlen(pText));
    else
        ((String_1400357E0*)(pThis + 0x20))->assign(pText, 0);
}
