struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x000000014130B5D0
void* sub_000000014130B5D0(void* pThis, void* pString)
{
    sub_000000014005CDA0((String_140035890*)pString, "", 0);
    return pString;
}
