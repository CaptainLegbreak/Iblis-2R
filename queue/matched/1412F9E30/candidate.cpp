struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_00000001417145D0[2017];   // 0x00000001417145D0

// Returns the text kept at g_00000001417145D0, as a string.
// 0x00000001412F9E30
String_1400357E0* sub_00000001412F9E30(void* pThis, String_1400357E0* pResult)
{
    sub_000000014005CDB0(pResult, g_00000001417145D0, 2016);
    return pResult;
}
