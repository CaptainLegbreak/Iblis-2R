// Assigns a C string to the string member at +0x20; an empty string is assigned with length 0.
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x0000000141358D80
void sub_0000000141358D80(char* pThis, const char* pText)
{
    if (*pText)
        ((String_140035890*)(pThis + 0x20))->assign(pText, strlen(pText));
    else
        ((String_140035890*)(pThis + 0x20))->assign(pText, 0);
}
