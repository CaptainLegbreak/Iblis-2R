struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x0000000141285EE0
void* sub_0000000141285EE0(void* pThis, void* pString)
{
    sub_000000014005CDB0((String_1400357E0*)pString, "", 0);
    return pString;
}
