struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

// 0x0000000140326D70
void sub_0000000140326D70(char* pThis, void* pData, int nCount)
{
    sub_000000014005F130((String_140035890*)(*(void**)(pThis + 8)), (const char*)pData, nCount);
}
