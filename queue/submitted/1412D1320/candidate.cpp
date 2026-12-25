struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// The last line of a crypto box message, as a string.
// 0x00000001412D1320
String_1400357E0* sub_00000001412D1320(String_1400357E0* pResult)
{
    sub_000000014005CDB0(pResult, "-----END BOTAN CRYPTOBOX MESSAGE-----", 37);
    return pResult;
}
