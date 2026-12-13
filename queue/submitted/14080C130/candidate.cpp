extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);

void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// Text loader: reports a value that is not a 32-bit integer, quoting at most 255 characters of it.
// 0x000000014080C130
void sub_000000014080C130(unsigned int* pFlags, const char* szValue)
{
    char szText[256];
    strncpy(szText, szValue, sizeof(szText) - 1);
    szText[sizeof(szText) - 1] = 0;
    sub_0000000140806280(pFlags, (void*)"Text loader: Syntax error in [int]: \"%s\", expecting \"i0\", with 'i0' a 32-bits integer", szText);
}
