struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x000000014130B5D0
void* sub_000000014130B5D0(void* pThis, void* pString)
{
    sub_000000014005CDA0((String_140035890*)pString, (const char*)g_00000001415F6C40, 0);
    return pString;
}
