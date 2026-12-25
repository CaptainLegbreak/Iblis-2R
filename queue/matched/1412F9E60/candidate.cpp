struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141713F00[1733];   // 0x0000000141713F00

// Returns the text kept at g_0000000141713F00, as a string.
// 0x00000001412F9E60
String_1400357E0* sub_00000001412F9E60(void* pThis, String_1400357E0* pResult)
{
    sub_000000014005CDB0(pResult, g_0000000141713F00, 1732);
    return pResult;
}
